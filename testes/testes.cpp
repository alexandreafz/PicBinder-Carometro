#include "carometro.h"
#include "fotos.h"
#include "zip.h"

#include <QImageWriter>
#include <QPainter>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QtTest>

static const QString kDados = QStringLiteral(DADOS);

class Testes : public QObject {
    Q_OBJECT
    static ListaLida ler(const QString &nome)
    {
        QString erro;
        const auto f = lerPlanilha(kDados + u'/' + nome, &erro);
        return montarLista(f, nome);
    }
    static ListaLida texto(const QByteArray &csv, const QString &aba = QStringLiteral("turma x"))
    {
        return montarLista({{aba, lerCsv(csv)}}, aba + QLatin1String(".csv"));
    }
    static QString toque(const QDir &d, const QString &nome, const QByteArray &conteudo = "x")
    {
        QDir().mkpath(QFileInfo(d.filePath(nome)).path());
        QFile f(d.filePath(nome));
        f.open(QIODevice::WriteOnly);
        f.write(conteudo);
        return d.filePath(nome);
    }

private slots:
    void planilhas_data()
    {
        QTest::addColumn<QString>("arquivo");
        for (const char *n : {"alunos.xlsx", "alunos.ods", "alunos.csv", "abas.xlsx", "students.xlsx"})
            QTest::newRow(n) << QString::fromLatin1(n);
    }
    void planilhas()
    {
        QFETCH(QString, arquivo);
        const auto l = ler(arquivo);
        QCOMPARE(l.turmas.size(), 3);
        QCOMPARE(l.turmas[0].nome, QStringLiteral("1A"));
        QCOMPARE(l.turmas[0].alunos.size(), 12);
        QCOMPARE(l.turmas[1].alunos.size(), 10);
        QCOMPARE(l.turmas[2].alunos.size(), 9);
        QCOMPARE(l.turmas[0].alunos[9].nome, QStringLiteral("JOÃO MIGUEL SIQUEIRA"));
        const auto csv = ler(QStringLiteral("alunos.csv"));
        for (int t = 0; t < 3; ++t)
            for (int i = 0; i < l.turmas[t].alunos.size(); ++i)
                QCOMPARE(l.turmas[t].alunos[i].matricula, csv.turmas[t].alunos[i].matricula);
    }
    void csvOutrosFormatos()
    {
        // Ordem do carômetro antigo, vírgula e colunas a mais
        auto l = texto("turma,num,matricula,nome,turno\n2B,1,77,\"SILVA, ANA\",Mat\n1A,1,12,Bia Reis,Mat\n");
        QCOMPARE(l.turmas.size(), 2);
        QCOMPARE(l.turmas[0].nome, QStringLiteral("1A"));
        QCOMPARE(l.turmas[1].alunos[0].nome, QStringLiteral("SILVA, ANA"));
        // Latin-1 (Excel antigo) e CRLF
        l = texto(QStringLiteral("RE;NOME;TURMA\r\n1001;JOSÉ ÇA;3C\r\n").toLatin1());
        QCOMPARE(l.turmas[0].alunos[0].nome, QStringLiteral("JOSÉ ÇA"));
        // Sem coluna de turma: o nome da aba
        l = texto("Matrícula\tNome\n1001\tAna\n");
        QCOMPARE(l.turmas[0].nome, QStringLiteral("turma x"));
        // Sem título
        l = texto("10231;Ana Lima;1A\n10232;Bia Reis;1A\n10233;Caio Melo;1B\n10234;Davi Luz;1B\n");
        QCOMPARE(l.turmas.size(), 2);
        QCOMPARE(l.turmas[1].alunos[1].nome, QStringLiteral("Davi Luz"));
        QCOMPARE(l.turmas[0].alunos[0].matricula, QStringLiteral("10231"));
    }
    void ingles()
    {
        auto l = texto("Student ID,Full name,Class,Grade\n9001,Ann Lee,1A,10\n9002,Bob Ray,1B,10\n");
        QCOMPARE(l.turmas.size(), 2);
        QCOMPARE(l.turmas[1].alunos[0].nome, QStringLiteral("Bob Ray"));
        idioma::ingles = true;
        QCOMPARE(csvDoPicBinder(l.turmas).split('\r').first(), QByteArray("\xEF\xBB\xBF" "ID;NAME;Class"));
        QCOMPARE(Opcoes().tituloDa("1A"), QStringLiteral("Photo Roster – 1A"));
        idioma::ingles = false;
        Opcoes o;
        QCOMPARE(o.tituloDa("1A"), QStringLiteral("Carômetro do 1A"));
        o.titulo = QStringLiteral("{CLASS} x");
        QCOMPARE(o.tituloDa("{class}"), QStringLiteral("{class} x"));
    }
    void repetidosESemMatricula()
    {
        const auto l = texto("RE;Nome;Turma\n10;Ana;1A\n010;Ana;1A\n10;Ana;1B\n;Bia;1A\n;;\nRE;Nome;Turma\n11;Caio;1a\n");
        QCOMPARE(l.repetidos, 1);
        QCOMPARE(l.semMatricula, 1);
        QCOMPARE(l.turmas.size(), 2);
        QCOMPARE(l.turmas[0].alunos.size(), 3); // Ana, Bia, Caio
    }
    void arquivosRuins()
    {
        QTemporaryDir t;
        const QDir d(t.path());
        QString erro;
        QVERIFY(lerPlanilha(toque(d, "a.xls", QByteArray("\xd0\xcf\x11\xe0\xa1\xb1\x1a\xe1", 8)), &erro).isEmpty());
        QVERIFY(erro.contains(QLatin1String(".xlsx")));
        QVERIFY(lerPlanilha(toque(d, "b.xlsx", "PK\x03\x04 estragado"), &erro).isEmpty());
        QVERIFY(!erro.isEmpty());
        QVERIFY(lerPlanilha(toque(d, "c.csv", ""), &erro).isEmpty());
        QVERIFY(lerPlanilha(d.filePath("nao-existe.csv"), &erro).isEmpty());
        // xlsx cortado em qualquer ponto: erro, sem travar
        QFile f(kDados + QLatin1String("/alunos.xlsx"));
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QByteArray bom = f.readAll();
        for (qsizetype n = 0; n < bom.size(); n += 61)
            lerPlanilha(toque(d, "d.xlsx", bom.left(n)), &erro);
        for (qsizetype n = 0; n < bom.size(); n += 37) {
            QByteArray ruim = bom;
            ruim[n] = char(ruim[n] ^ 0x5a);
            lerPlanilha(toque(d, "e.xlsx", ruim), &erro);
        }
    }
    void ordemDasTurmas()
    {
        QStringList t{"10A", "2B", "1A", "2A", "1º Ano B", "1º Ano A", "EJA"};
        std::sort(t.begin(), t.end(), menorNatural);
        QCOMPARE(t, QStringList({"1A", "1º Ano A", "1º Ano B", "2A", "2B", "10A", "EJA"}));
    }
    void fotoPelaMatricula()
    {
        QTemporaryDir t;
        const QDir d(t.path());
        toque(d, "902717.jpg");
        toque(d, "2A/2A_903390.jpg");
        toque(d, "ana-lima-904049.JPG");
        toque(d, "00555.png");
        toque(d, "906000 (2).jpg");
        toque(d, "joao-souza.jpg");
        toque(d, "joao-souza.txt", "João Souza\nRE: 907538\nTurma: 2A\n");
        toque(d, "1A_17.jpg");
        Fotos f;
        f.ler(t.path());
        QCOMPARE(f.total(), 7);
        QVERIFY(f.achar("902717").endsWith("902717.jpg"));
        QVERIFY(f.achar("903390").endsWith("2A_903390.jpg"));
        QVERIFY(f.achar("904049").endsWith("904049.JPG"));
        QVERIFY(f.achar("555").endsWith("00555.png"));
        QVERIFY(f.achar("906000").endsWith("(2).jpg"));
        QVERIFY(f.achar("907538").endsWith("joao-souza.jpg"));
        QVERIFY(f.achar("17").endsWith("1A_17.jpg"));
        for (const char *n : {"2", "9027", "02717", "2A", ""})
            QVERIFY2(f.achar(QString::fromLatin1(n)).isEmpty(), n);
        // Nome exato vale mais que o com prefixo
        toque(d, "2A_902717.jpg");
        f.ler(t.path());
        QCOMPARE(QFileInfo(f.achar("902717")).fileName(), QStringLiteral("902717.jpg"));
    }
    void fotoMaisNova()
    {
        QTemporaryDir t;
        const QDir d(t.path());
        for (const auto &[n, dias] : {std::pair{"1A_5001.jpg", -3}, std::pair{"2B_5001.jpg", -1}, std::pair{"3C_5001.jpg", -2}}) {
            QFile f(toque(d, QString::fromLatin1(n)));
            QVERIFY(f.open(QIODevice::ReadWrite));
            f.setFileTime(QDateTime::currentDateTime().addDays(dias), QFileDevice::FileModificationTime);
        }
        Fotos f;
        f.ler(t.path());
        QVERIFY(f.achar("5001").endsWith("2B_5001.jpg"));
    }
    void pdf()
    {
        QTemporaryDir t;
        auto l = ler(QStringLiteral("alunos.xlsx"));
        Fotos f;
        f.ler(kDados + QLatin1String("/fotos"));
        f.ligar(l.turmas);
        QCOMPARE(l.turmas[0].semFoto(), 1);
        QCOMPARE(l.turmas[1].semFoto(), 1);
        QCOMPARE(l.turmas[2].semFoto(), 0);
        Opcoes o;
        const Carometro c(l.turmas[0], o);
        QCOMPARE(c.paginas(), 2);
        QString erro;
        int passos = 0;
        QVERIFY(c.gravar(t.filePath("1A.pdf"), &erro, [&] { ++passos; return true; }));
        QCOMPARE(passos, 12);
        QFile pdf(t.filePath("1A.pdf"));
        QVERIFY(pdf.open(QIODevice::ReadOnly));
        const QByteArray b = pdf.readAll();
        QVERIFY(b.startsWith("%PDF"));
        QVERIFY(b.contains("LiberationSans"));
        o.mostrarSemFoto = false;
        l.turmas[1].alunos.resize(9);
        QCOMPARE(Carometro(l.turmas[1], o).paginas(), 1); // 9 alunos, 1 sem foto
        // Cancelar não deixa arquivo
        QVERIFY(!c.gravar(t.filePath("x.pdf"), &erro, [] { return false; }));
        QVERIFY(!QFile::exists(t.filePath("x.pdf")));
        // Pasta que não existe: erro explicado
        QVERIFY(!c.gravar(t.filePath("nao/existe.pdf"), &erro));
        QVERIFY(erro.contains(QLatin1String("existe.pdf")));
    }
    void fotoNoLugarCerto()
    {
        // Foto deitada, metade vermelha e metade azul: recorta no centro e enche o quadro.
        QTemporaryDir t;
        QImage img(800, 300, QImage::Format_RGB32);
        img.fill(Qt::red);
        QPainter p(&img);
        p.fillRect(400, 0, 400, 300, Qt::blue);
        p.end();
        // PNG e JPEG girado pelo EXIF
        img.save(t.filePath("1.png"));
        QImageWriter w(t.filePath("2.jpg"));
        w.setTransformation(QImageIOHandler::TransformationRotate90);
        w.write(img);
        QFile::copy(kDados + QLatin1String("/alunos.csv"), t.filePath("3.jpg")); // não é foto
        Turma turma{"1A", {{"1", "A", "1A", t.filePath("1.png")}, {"2", "B", "1A", t.filePath("2.jpg")}, {"3", "C", "1A", t.filePath("3.jpg")}}};
        const Carometro c(turma, {});
        const QImage pag = c.pagina(0, 842);
        const auto parecida = [&](int x, int y, const QColor &c) {
            const QColor q = pag.pixelColor(x, y);
            return qAbs(q.red() - c.red()) < 40 && qAbs(q.green() - c.green()) < 40 && qAbs(q.blue() - c.blue()) < 40;
        };
        QVERIFY(parecida(60, 110, Qt::red) && parecida(60, 285, Qt::red));
        QVERIFY(parecida(200, 110, Qt::blue) && parecida(200, 285, Qt::blue));
        QVERIFY(parecida(50, 200, Qt::white) && parecida(212, 200, Qt::white));
        QVERIFY(parecida(253, 110, Qt::red) && parecida(395, 110, Qt::red));
        QVERIFY(parecida(253, 285, Qt::blue) && parecida(395, 285, Qt::blue));
        QCOMPARE(c.ilegiveis().size(), 1);
    }
    void nomesDosArquivos()
    {
        QCOMPARE(nomeDoPdf("2A"), QStringLiteral("2A.pdf"));
        QCOMPARE(nomeDoPdf("2º A/B: manhã"), QStringLiteral("2º A-B- manhã.pdf"));
        QCOMPARE(nomeDoPdf("../../x"), QStringLiteral("-..-x.pdf"));
        QCOMPARE(nomeDoPdf("CON"), QStringLiteral("Turma CON.pdf"));
        QCOMPARE(nomeDoPdf("..."), QStringLiteral("Turma.pdf"));
    }
    void listaParaOCelular()
    {
        const auto l = texto("Turma;Nome;Matrícula\n1A;\"Lima; Ana\";10\n");
        QCOMPARE(csvDoPicBinder(l.turmas), QByteArray("\xEF\xBB\xBF" "RE;NOME;Turma\r\n10;\"Lima; Ana\";1A\r\n"));
        const auto volta = texto(csvDoPicBinder(l.turmas));
        QCOMPARE(volta.turmas[0].alunos[0].nome, QStringLiteral("Lima; Ana"));
    }
};

QTEST_MAIN(Testes)
#include "testes.moc"
