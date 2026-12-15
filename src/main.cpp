#include "janela.h"

#include "idioma.h"
#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QIcon>
#include <QLibraryInfo>
#include <QLocale>
#include <QSettings>
#include <QTextStream>
#include <QTranslator>
#include <functional>

// Botões do próprio Qt (janelas de abrir e salvar) em português.
static void traduzirQt(QApplication &app, QTranslator &t)
{
    app.removeTranslator(&t);
    if (idioma::ingles)
        return;
    for (const QString &pasta : {QLibraryInfo::path(QLibraryInfo::TranslationsPath), QApplication::applicationDirPath() + QStringLiteral("/translations")})
        // O pacote do Windows junta tudo em qt_pt_BR.
        if (t.load(QStringLiteral("qtbase_pt_BR"), pasta) || t.load(QStringLiteral("qt_pt_BR"), pasta)) {
            app.installTranslator(&t);
            return;
        }
}

// Sem janela: picbinder-carometro --lista X --fotos Y --saida Z --gerar
static int gerarSemJanela(const QString &lista, const QString &fotos, const QString &saida)
{
    QTextStream out(stdout), err(stderr);
    QString erro;
    const auto folhas = lerPlanilha(lista, &erro);
    if (folhas.isEmpty()) {
        err << erro << Qt::endl;
        return 1;
    }
    ListaLida l = montarLista(folhas, lista);
    if (l.turmas.isEmpty()) {
        err << tl("Colunas da matrícula e do nome não encontradas.", "Student ID and name columns not found.") << Qt::endl;
        return 1;
    }
    Fotos f;
    f.ler(fotos);
    f.ligar(l.turmas);
    QDir().mkpath(saida);
    int erros = 0;
    for (const Turma &t : l.turmas) {
        const Carometro c(t, {});
        const QString arquivo = saida + u'/' + nomeDoPdf(t.nome);
        if (c.gravar(arquivo, &erro)) {
            out << arquivo << tl(": %1 alunos, %2 sem foto, %3 páginas", ": %1 students, %2 with no photo, %3 pages").arg(t.alunos.size()).arg(t.semFoto()).arg(c.paginas()) << Qt::endl;
        } else {
            err << erro << Qt::endl;
            ++erros;
        }
    }
    return erros ? 1 : 0;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName(QStringLiteral("picbinder-carometro"));
    QApplication::setApplicationName(QStringLiteral("picbinder-carometro"));
    QApplication::setApplicationVersion(QStringLiteral(APP_VERSION));
    QApplication::setDesktopFileName(QStringLiteral("picbinder-carometro"));
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/carometro.png")));
    QSettings::setDefaultFormat(QSettings::IniFormat);

    // Idioma: --lang, a opção salva ou o do sistema (fora do português, inglês).
    QString lingua = QSettings().value(QStringLiteral("idioma")).toString();
    const QStringList args = QApplication::arguments();
    if (const auto i = args.indexOf(QStringLiteral("--lang")); i > 0)
        lingua = args.value(i + 1);
    idioma::ingles = lingua.isEmpty() ? QLocale::system().language() != QLocale::Portuguese
                                      : !lingua.startsWith(QLatin1String("pt"), Qt::CaseInsensitive);
    QTranslator qt;
    traduzirQt(app, qt);

    QCommandLineParser p;
    p.setApplicationDescription(tl("Gera o carômetro em PDF, um arquivo por turma.", "Creates photo rosters in PDF, one file per class."));
    p.addHelpOption();
    p.addVersionOption();
    const QCommandLineOption lista({QStringLiteral("lista"), QStringLiteral("list")}, tl("Planilha .xlsx, .ods ou .csv.", ".xlsx, .ods or .csv spreadsheet."), tl("arquivo", "file"));
    const QCommandLineOption fotos({QStringLiteral("fotos"), QStringLiteral("photos")}, tl("Pasta das fotos.", "Photo folder."), tl("pasta", "folder"));
    const QCommandLineOption saida({QStringLiteral("saida"), QStringLiteral("output")}, tl("Pasta dos PDFs.", "PDF folder."), tl("pasta", "folder"));
    const QCommandLineOption gerar({QStringLiteral("gerar"), QStringLiteral("generate")}, tl("Gera sem abrir a janela.", "Creates the PDFs without opening the window."));
    const QCommandLineOption aba({QStringLiteral("aba"), QStringLiteral("tab")}, tl("Abre na aba 0 (prévia) ou 1 (sem foto).", "Opens on tab 0 (preview) or 1 (no photo)."), QStringLiteral("n"), QStringLiteral("0"));
    const QCommandLineOption lang(QStringLiteral("lang"), tl("Idioma: pt ou en.", "Language: pt or en."), QStringLiteral("pt|en"));
    p.addOptions({lista, fotos, saida, gerar, aba, lang});
    p.process(app);

    if (p.isSet(gerar)) {
        if (!p.isSet(lista) || !p.isSet(fotos) || !p.isSet(saida)) {
            QTextStream(stderr) << tl("Use --lista, --fotos e --saida junto com --gerar.", "Use --list, --photos and --output together with --generate.") << Qt::endl;
            return 2;
        }
        return gerarSemJanela(p.value(lista), p.value(fotos), p.value(saida));
    }
    auto *j = new Janela;
    j->show();
    if (p.isSet(saida))
        j->definirSaida(p.value(saida));
    if (p.isSet(lista))
        j->abrirLista(p.value(lista));
    if (p.isSet(fotos))
        j->abrirFotos(p.value(fotos));
    j->mostrarAba(p.value(aba).toInt());

    const std::function<void()> trocar = [&] {
        traduzirQt(app, qt);
        auto *nova = new Janela;
        nova->continuarDe(*j);
        QObject::connect(nova, &Janela::idiomaTrocado, nova, [&] { trocar(); }, Qt::QueuedConnection);
        nova->show();
        j->hide();
        j->deleteLater();
        j = nova;
    };
    QObject::connect(j, &Janela::idiomaTrocado, j, [&] { trocar(); }, Qt::QueuedConnection);
    const int r = app.exec();
    delete j;
    return r;
}
