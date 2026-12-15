#include "janela.h"

#include "idioma.h"
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDesktopServices>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QDragEnterEvent>
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMenuBar>
#include <QMessageBox>
#include <QMimeData>
#include <QPainter>
#include <QPlainTextEdit>
#include <QProgressDialog>
#include <QPushButton>
#include <QSaveFile>
#include <QSettings>
#include <QSplitter>
#include <QStandardPaths>
#include <QTabWidget>
#include <QThread>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>
#include <atomic>

// A página do carômetro, do tamanho que couber.
class Previa : public QWidget {
public:
    Previa() { setMinimumSize(420, 300); }
    void mostrar(const QImage &img, const QString &texto = {})
    {
        m_img = img;
        m_texto = texto;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        if (m_img.isNull()) {
            p.setPen(palette().color(QPalette::PlaceholderText));
            p.drawText(rect().adjusted(30, 30, -30, -30), Qt::AlignCenter | Qt::TextWordWrap, m_texto);
            return;
        }
        QRect r(QPoint(), m_img.size().scaled(size() - QSize(8, 8), Qt::KeepAspectRatio));
        r.moveCenter(rect().center());
        p.fillRect(r.translated(3, 3), QColor(0, 0, 0, 50));
        p.drawImage(r, m_img);
        p.setPen(QColor(0, 0, 0, 70));
        p.drawRect(r);
    }

private:
    QImage m_img;
    QString m_texto;
};

namespace {
const int kTurmaPelaAba = -1;
const QString kAutor = QStringLiteral("https://github.com/alexandreafz/alexandreafz");
const QString kProjeto = QStringLiteral("https://github.com/alexandreafz/PicBinder-Carometro");
const QString kPicBinder = QStringLiteral("https://github.com/alexandreafz/picbinder");
const QString kPicBinderAuto = QStringLiteral("https://github.com/alexandreafz/PicBinderAuto");

QString plural(int n, const QString &um, const QString &varios)
{
    return QString::number(n) + u' ' + (n == 1 ? um : varios);
}
} // namespace

Janela::Janela()
{
    setWindowTitle(tl("PicBinder Carômetro", "PicBinder Photo Roster"));
    setAcceptDrops(true);

    const auto campo = [](const QString &dica) {
        auto *c = new QLineEdit;
        c->setReadOnly(true);
        c->setPlaceholderText(dica);
        return c;
    };
    const auto linha = [](QWidget *a, QWidget *b) {
        auto *l = new QHBoxLayout;
        l->addWidget(a, 1);
        l->addWidget(b);
        return l;
    };
    const auto resumo = [] {
        auto *l = new QLabel;
        l->setWordWrap(true);
        return l;
    };

    // 1. Lista
    auto *caixaLista = new QGroupBox(tl("1. Lista dos alunos", "1. Student list"));
    m_campoLista = campo(tl("Planilha .xlsx, .ods ou .csv", ".xlsx, .ods or .csv spreadsheet"));
    auto *botaoLista = new QPushButton(tl("Abrir lista…", "Open list…"));
    m_colMatricula = new QComboBox;
    m_colNome = new QComboBox;
    m_colTurma = new QComboBox;
    auto *colunas = new QGridLayout;
    int c = 0;
    for (const auto &[rotulo, combo] : {std::pair{tl("Matrícula/RE:", "Student ID:"), m_colMatricula},
                                        std::pair{tl("Nome:", "Name:"), m_colNome},
                                        std::pair{tl("Turma:", "Class:"), m_colTurma}}) {
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        combo->setMinimumContentsLength(8);
        combo->setToolTip(tl("Coluna da planilha. O programa acha sozinho; troque se estiver errada.", "Spreadsheet column. The program finds it by itself; change it if it is wrong."));
        auto *l = new QLabel(rotulo);
        l->setBuddy(combo);
        colunas->addWidget(l, 0, c);
        colunas->addWidget(combo, 1, c);
        colunas->setColumnStretch(c++, 1);
        connect(combo, &QComboBox::activated, this, &Janela::remontar);
    }
    m_resumoLista = resumo();
    m_listaCelular = new QPushButton(tl("Salvar lista para o celular…", "Save list for the phone…"));
    m_listaCelular->setToolTip(tl("Cria o .csv (RE;NOME;Turma) para importar no modo Lista do PicBinder.", "Creates the .csv (ID;NAME;Class) to import in PicBinder’s List mode."));
    auto *vLista = new QVBoxLayout(caixaLista);
    vLista->addLayout(linha(m_campoLista, botaoLista));
    vLista->addLayout(colunas);
    vLista->addWidget(m_resumoLista);
    vLista->addWidget(m_listaCelular, 0, Qt::AlignLeft);

    // 2. Fotos
    auto *caixaFotos = new QGroupBox(tl("2. Fotos", "2. Photos"));
    m_campoFotos = campo(tl("Pasta com as fotos (inclui as subpastas)", "Folder with the photos (includes subfolders)"));
    auto *botaoFotos = new QPushButton(tl("Escolher pasta…", "Choose folder…"));
    m_resumoFotos = resumo();
    auto *vFotos = new QVBoxLayout(caixaFotos);
    vFotos->addLayout(linha(m_campoFotos, botaoFotos));
    vFotos->addWidget(m_resumoFotos);

    // 3. Carômetros
    auto *caixaPdf = new QGroupBox(tl("3. Carômetros (um PDF por turma)", "3. Photo rosters (one PDF per class)"));
    m_turmas = new QTreeWidget;
    m_turmas->setHeaderLabels({tl("Turma", "Class"), tl("Alunos", "Students"), tl("Com foto", "With photo"), tl("Sem foto", "No photo")});
    m_turmas->setRootIsDecorated(false);
    m_turmas->setUniformRowHeights(true);
    m_turmas->header()->setStretchLastSection(false);
    m_turmas->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    for (int i = 1; i < 4; ++i)
        m_turmas->header()->setSectionResizeMode(i, QHeaderView::ResizeToContents);
    m_turmas->setMinimumHeight(110);
    auto *todas = new QPushButton(tl("Marcar todas", "Select all"));
    auto *nenhuma = new QPushButton(tl("Desmarcar todas", "Select none"));
    auto *hMarcar = new QHBoxLayout;
    hMarcar->addWidget(todas);
    hMarcar->addWidget(nenhuma);
    hMarcar->addStretch();
    m_titulo = new QLineEdit(Opcoes().titulo);
    m_titulo->setToolTip(tl("{turma} é trocado pelo nome da turma.", "{class} is replaced with the class name."));
    m_ordem = new QComboBox;
    m_ordem->addItems({tl("A mesma da lista", "Same as the list"), tl("Alfabética", "Alphabetical")});
    m_mostrarSemFoto = new QCheckBox(tl("Mostrar quem está sem foto (com um quadro cinza)", "Show students with no photo (with a gray box)"));
    m_mostrarSemFoto->setChecked(true);
    m_campoSaida = campo(tl("Onde salvar os PDFs", "Where to save the PDFs"));
    auto *botaoSaida = new QPushButton(tl("Trocar…", "Change…"));
    auto *form = new QFormLayout;
    form->addRow(tl("Título:", "Title:"), m_titulo);
    form->addRow(tl("Ordem:", "Order:"), m_ordem);
    form->addRow(m_mostrarSemFoto);
    form->addRow(tl("Salvar em:", "Save to:"), linha(m_campoSaida, botaoSaida));
    auto *vPdf = new QVBoxLayout(caixaPdf);
    vPdf->addWidget(m_turmas, 1);
    vPdf->addLayout(hMarcar);
    vPdf->addLayout(form);

    m_gerar = new QPushButton(tl("Gerar carômetros", "Create photo rosters"));
    m_gerar->setDefault(true);
    QFont negrito = m_gerar->font();
    negrito.setBold(true);
    m_gerar->setFont(negrito);
    m_gerar->setMinimumHeight(38);
    auto *hGerar = new QHBoxLayout;
    auto *idiomas = new QComboBox;
    idiomas->addItems({QStringLiteral("Português"), QStringLiteral("English")});
    idiomas->setCurrentIndex(idioma::ingles);
    idiomas->setToolTip(QStringLiteral("Idioma / Language"));
    connect(idiomas, &QComboBox::activated, this, [this](int i) {
        if (bool(i) == idioma::ingles)
            return;
        idioma::ingles = i;
        QSettings().setValue(QStringLiteral("idioma"), i ? QStringLiteral("en") : QStringLiteral("pt"));
        emit idiomaTrocado();
    });
    hGerar->addWidget(idiomas);
    hGerar->addWidget(m_gerar, 1);

    auto *esquerda = new QWidget;
    auto *vEsq = new QVBoxLayout(esquerda);
    vEsq->setContentsMargins(0, 0, 0, 0);
    vEsq->addWidget(caixaLista);
    vEsq->addWidget(caixaFotos);
    vEsq->addWidget(caixaPdf, 1);
    vEsq->addLayout(hGerar);

    // Direita: prévia e quem está sem foto
    m_previa = new Previa;
    m_anterior = new QPushButton(tl("‹ Anterior", "‹ Previous"));
    m_proxima = new QPushButton(tl("Próxima ›", "Next ›"));
    m_textoPagina = new QLabel;
    m_textoPagina->setAlignment(Qt::AlignCenter);
    auto *hPag = new QHBoxLayout;
    hPag->addWidget(m_anterior);
    hPag->addWidget(m_textoPagina, 1);
    hPag->addWidget(m_proxima);
    auto *abaPrevia = new QWidget;
    auto *vPrevia = new QVBoxLayout(abaPrevia);
    vPrevia->addWidget(m_previa, 1);
    vPrevia->addLayout(hPag);
    m_semFoto = new QTreeWidget;
    m_semFoto->setHeaderLabels({tl("Turma", "Class"), tl("Matrícula/RE", "Student ID"), tl("Nome", "Name")});
    m_semFoto->setRootIsDecorated(false);
    m_semFoto->setUniformRowHeights(true);
    m_salvarSemFoto = new QPushButton(tl("Salvar esta lista…", "Save this list…"));
    auto *abaSem = new QWidget;
    auto *vSem = new QVBoxLayout(abaSem);
    vSem->addWidget(m_semFoto, 1);
    vSem->addWidget(m_salvarSemFoto, 0, Qt::AlignLeft);
    m_abas = new QTabWidget;
    m_abas->addTab(abaPrevia, tl("Prévia", "Preview"));
    m_abas->addTab(abaSem, tl("Sem foto", "No photo"));

    auto *divisor = new QSplitter;
    divisor->addWidget(esquerda);
    divisor->addWidget(m_abas);
    divisor->setStretchFactor(0, 0);
    divisor->setStretchFactor(1, 1);
    divisor->setChildrenCollapsible(false);
    divisor->setSizes({470, 730});
    auto *centro = new QWidget;
    auto *vCentro = new QVBoxLayout(centro);
    vCentro->addWidget(divisor);
    setCentralWidget(centro);
    criarMenu();
    resize(1220, 764);

    connect(botaoLista, &QPushButton::clicked, this, [this] {
        const QString f = QFileDialog::getOpenFileName(
            this, tl("Abrir a lista dos alunos", "Open the student list"),
            m_arquivo.isEmpty() ? QSettings().value(QStringLiteral("lista")).toString() : m_arquivo,
            tl("Listas (*.xlsx *.xlsm *.ods *.csv *.txt *.tsv);;Todos os arquivos (*)", "Lists (*.xlsx *.xlsm *.ods *.csv *.txt *.tsv);;All files (*)"));
        if (!f.isEmpty())
            abrirLista(f);
    });
    connect(botaoFotos, &QPushButton::clicked, this, [this] {
        const QString p = QFileDialog::getExistingDirectory(
            this, tl("Pasta das fotos", "Photo folder"),
            m_pastaFotos.isEmpty() ? QSettings().value(QStringLiteral("fotos")).toString() : m_pastaFotos);
        if (!p.isEmpty())
            abrirFotos(p);
    });
    connect(botaoSaida, &QPushButton::clicked, this, [this] {
        const QString p = QFileDialog::getExistingDirectory(this, tl("Onde salvar os PDFs", "Where to save the PDFs"), pastaDeSaida());
        if (!p.isEmpty())
            definirSaida(p);
    });
    connect(m_listaCelular, &QPushButton::clicked, this, &Janela::salvarListaDoCelular);
    connect(m_salvarSemFoto, &QPushButton::clicked, this, &Janela::salvarSemFoto);
    connect(m_gerar, &QPushButton::clicked, this, &Janela::gerar);
    const auto marcar = [this](Qt::CheckState e) {
        for (int i = 0; i < m_turmas->topLevelItemCount(); ++i)
            m_turmas->topLevelItem(i)->setCheckState(0, e);
    };
    connect(todas, &QPushButton::clicked, this, [marcar] { marcar(Qt::Checked); });
    connect(nenhuma, &QPushButton::clicked, this, [marcar] { marcar(Qt::Unchecked); });
    connect(m_turmas, &QTreeWidget::itemChanged, this, [this] {
        if (!m_enchendo)
            atualizarBotoes();
    });
    connect(m_turmas, &QTreeWidget::currentItemChanged, this, [this](QTreeWidgetItem *i) {
        if (m_enchendo || !i)
            return;
        m_turmaAtual = m_turmas->indexOfTopLevelItem(i);
        m_pagina = 0;
        atualizarPrevia();
    });
    const auto recomecar = [this] {
        m_pagina = 0;
        atualizarPrevia();
    };
    connect(m_titulo, &QLineEdit::textChanged, this, recomecar);
    connect(m_ordem, &QComboBox::currentIndexChanged, this, recomecar);
    connect(m_mostrarSemFoto, &QCheckBox::toggled, this, recomecar);
    connect(m_anterior, &QPushButton::clicked, this, [this] {
        --m_pagina;
        atualizarPrevia();
    });
    connect(m_proxima, &QPushButton::clicked, this, [this] {
        ++m_pagina;
        atualizarPrevia();
    });

    preencherColunas();
    remontar();
}

void Janela::continuarDe(const Janela &o)
{
    setGeometry(o.geometry());
    m_campoSaida->setText(o.m_campoSaida->text());
    if (!o.m_arquivo.isEmpty())
        abrirLista(o.m_arquivo);
    if (!o.m_pastaFotos.isEmpty())
        abrirFotos(o.m_pastaFotos);
}

void Janela::mostrarAba(int n) { m_abas->setCurrentIndex(n); }

void Janela::dragEnterEvent(QDragEnterEvent *e)
{
    if (e->mimeData()->hasUrls() && e->mimeData()->urls().first().isLocalFile())
        e->acceptProposedAction();
}

void Janela::dropEvent(QDropEvent *e)
{
    // Pasta = fotos; arquivo = lista.
    for (const QUrl &u : e->mimeData()->urls()) {
        const QFileInfo f(u.toLocalFile());
        if (f.isDir())
            abrirFotos(f.absoluteFilePath());
        else if (f.isFile())
            abrirLista(f.absoluteFilePath());
    }
}

void Janela::abrirLista(const QString &arquivo)
{
    QString erro;
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const QList<Folha> folhas = lerPlanilha(arquivo, &erro);
    QApplication::restoreOverrideCursor();
    if (folhas.isEmpty()) {
        QMessageBox::warning(this, tl("Abrir lista", "Open list"), erro);
        return;
    }
    m_arquivo = QFileInfo(arquivo).absoluteFilePath();
    m_folhas = folhas;
    m_campoLista->setText(QDir::toNativeSeparators(m_arquivo));
    QSettings().setValue(QStringLiteral("lista"), m_arquivo);
    if (m_campoSaida->text().isEmpty())
        definirSaida(QFileInfo(m_arquivo).absolutePath() + tl("/Carometros", "/Photo rosters"));
    preencherColunas();
    remontar();
    if (m_lista.turmas.isEmpty())
        QMessageBox::information(this, tl("Abrir lista", "Open list"),
                                 tl("O programa não achou sozinho as colunas da matrícula e do nome.\nEscolha as colunas embaixo do nome do arquivo.", "The program could not find the student ID and name columns by itself.\nChoose the columns below the file name."));
}

void Janela::abrirFotos(const QString &pasta)
{
    m_pastaFotos = pasta;
    m_campoFotos->setText(QDir::toNativeSeparators(pasta));
    QSettings().setValue(QStringLiteral("fotos"), pasta);
    QApplication::setOverrideCursor(Qt::WaitCursor);
    m_fotos.ler(pasta);
    QApplication::restoreOverrideCursor();
    religar();
}

void Janela::definirSaida(const QString &pasta) { m_campoSaida->setText(QDir::toNativeSeparators(pasta)); }
QString Janela::pastaDeSaida() const { return QDir::fromNativeSeparators(m_campoSaida->text()); }

void Janela::preencherColunas()
{
    // Os títulos vêm da primeira aba em que as colunas foram achadas.
    const Folha *folha = m_folhas.isEmpty() ? nullptr : &m_folhas.first();
    Colunas col;
    for (const Folha &f : m_folhas) {
        const Colunas a = acharColunas(f);
        if (a.completa()) {
            col = a;
            folha = &f;
            break;
        }
    }
    qsizetype n = 0;
    if (folha)
        for (const auto &l : folha->linhas)
            n = qMax(n, l.size());
    for (QComboBox *combo : {m_colMatricula, m_colNome, m_colTurma}) {
        combo->clear();
        combo->setEnabled(folha);
    }
    if (folha)
        m_colTurma->addItem(tl("(nome da aba ou do arquivo)", "(sheet or file name)"), kTurmaPelaAba);
    for (int i = 0; i < n; ++i) {
        QString t = folha->linhas.value(qMax(0, col.titulo)).value(i);
        if (t.isEmpty())
            t = tl("Coluna %1", "Column %1").arg(i + 1);
        for (QComboBox *combo : {m_colMatricula, m_colNome, m_colTurma})
            combo->addItem(t, i);
    }
    m_colMatricula->setCurrentIndex(m_colMatricula->findData(col.matricula));
    m_colNome->setCurrentIndex(m_colNome->findData(col.nome));
    m_colTurma->setCurrentIndex(m_colTurma->findData(col.turma));
}

void Janela::remontar()
{
    m_lista = {};
    if (!m_folhas.isEmpty() && m_colMatricula->currentIndex() >= 0 && m_colNome->currentIndex() >= 0) {
        Colunas c;
        c.matricula = m_colMatricula->currentData().toInt();
        c.nome = m_colNome->currentData().toInt();
        c.turma = m_colTurma->currentData().toInt();
        // Sem mudança na janela, cada aba usa as colunas que o programa achou nela.
        const Colunas *escolhidas = &c;
        for (const Folha &f : m_folhas) {
            const Colunas a = acharColunas(f);
            if (a.completa()) {
                if (a.matricula == c.matricula && a.nome == c.nome && a.turma == c.turma)
                    escolhidas = nullptr;
                break;
            }
        }
        m_lista = montarLista(m_folhas, m_arquivo, escolhidas);
    }
    QStringList t;
    if (m_folhas.isEmpty()) {
        t << tl("A planilha precisa ter a matrícula (ou RE), o nome e a turma de cada aluno.", "The spreadsheet must have each student’s ID, name and class.");
    } else {
        t << plural(m_lista.total(), tl("aluno", "student"), tl("alunos", "students")) + tl(" em ", " in ")
                 + plural(int(m_lista.turmas.size()), tl("turma", "class"), tl("turmas", "classes")) + u'.';
        if (m_lista.repetidos)
            t << plural(m_lista.repetidos, tl("linha repetida ignorada.", "repeated row ignored."), tl("linhas repetidas ignoradas.", "repeated rows ignored."));
        if (m_lista.semMatricula)
            t << plural(m_lista.semMatricula, tl("aluno sem matrícula na lista.", "student with no ID in the list."), tl("alunos sem matrícula na lista.", "students with no ID in the list."));
    }
    m_resumoLista->setText(t.join(u' '));
    m_turmaAtual = 0;
    m_pagina = 0;
    religar();
}

void Janela::religar()
{
    m_fotos.ligar(m_lista.turmas);
    QString t;
    if (m_pastaFotos.isEmpty()) {
        t = tl("O nome da foto precisa ter a matrícula: 902717.jpg ou 2A_902717.jpg.", "The photo name must contain the student ID: 902717.jpg or 2A_902717.jpg.");
    } else {
        t = plural(m_fotos.total(), tl("foto na pasta", "photo in the folder"), tl("fotos na pasta", "photos in the folder"));
        if (!m_lista.turmas.isEmpty()) {
            int com = 0;
            for (const Turma &x : m_lista.turmas)
                com += int(x.alunos.size()) - x.semFoto();
            t += tl("; %1 de %2 alunos com foto", "; %1 of %2 students with a photo").arg(com).arg(m_lista.total());
        }
        t += u'.';
    }
    m_resumoFotos->setText(t);
    atualizarTurmas();
    atualizarPrevia();
    atualizarBotoes();
}

void Janela::atualizarTurmas()
{
    m_enchendo = true;
    QStringList desmarcadas;
    for (int i = 0; i < m_turmas->topLevelItemCount(); ++i)
        if (m_turmas->topLevelItem(i)->checkState(0) == Qt::Unchecked)
            desmarcadas << m_turmas->topLevelItem(i)->text(0);
    m_turmas->clear();
    m_semFoto->clear();
    for (const Turma &t : m_lista.turmas) {
        const int sem = t.semFoto();
        auto *i = new QTreeWidgetItem({t.nome, QString::number(t.alunos.size()),
                                       QString::number(t.alunos.size() - sem), QString::number(sem)});
        i->setCheckState(0, desmarcadas.contains(t.nome) ? Qt::Unchecked : Qt::Checked);
        for (int c = 1; c < 4; ++c)
            i->setTextAlignment(c, Qt::AlignRight | Qt::AlignVCenter);
        if (sem) {
            QFont f = i->font(3);
            f.setBold(true);
            i->setFont(3, f);
        }
        m_turmas->addTopLevelItem(i);
        for (const Aluno &a : t.alunos)
            if (a.foto.isEmpty())
                m_semFoto->addTopLevelItem(new QTreeWidgetItem({a.turma, a.matricula, a.nome}));
    }
    for (int c = 0; c < 3; ++c)
        m_semFoto->resizeColumnToContents(c);
    m_abas->setTabText(1, tl("Sem foto (%1)", "No photo (%1)").arg(m_semFoto->topLevelItemCount()));
    if (m_turmaAtual < m_turmas->topLevelItemCount())
        m_turmas->setCurrentItem(m_turmas->topLevelItem(m_turmaAtual));
    m_enchendo = false;
}

Opcoes Janela::opcoes() const
{
    Opcoes o;
    if (!m_titulo->text().trimmed().isEmpty())
        o.titulo = m_titulo->text().trimmed();
    o.mostrarSemFoto = m_mostrarSemFoto->isChecked();
    o.alfabetica = m_ordem->currentIndex() == 1;
    return o;
}

void Janela::atualizarPrevia()
{
    if (m_turmaAtual >= m_lista.turmas.size()) {
        m_previa->mostrar({}, tl("Abra a lista dos alunos e escolha a pasta das fotos.\n\nVocê também pode arrastar a planilha e a pasta para esta janela.", "Open the student list and choose the photo folder.\n\nYou can also drag the spreadsheet and the folder into this window."));
        m_textoPagina->clear();
        m_anterior->setEnabled(false);
        m_proxima->setEnabled(false);
        return;
    }
    const Turma &t = m_lista.turmas[m_turmaAtual];
    const Carometro c(t, opcoes());
    m_pagina = qBound(0, m_pagina, c.paginas() - 1);
    m_previa->mostrar(c.pagina(m_pagina, 1400));
    m_textoPagina->setText(tl("%1 · página %2 de %3", "%1 · page %2 of %3").arg(t.nome).arg(m_pagina + 1).arg(c.paginas()));
    m_anterior->setEnabled(m_pagina > 0);
    m_proxima->setEnabled(m_pagina < c.paginas() - 1);
}

QList<int> Janela::marcadas() const
{
    QList<int> r;
    for (int i = 0; i < m_turmas->topLevelItemCount(); ++i)
        if (m_turmas->topLevelItem(i)->checkState(0) == Qt::Checked)
            r << i;
    return r;
}

void Janela::atualizarBotoes()
{
    const int n = int(marcadas().size());
    m_gerar->setEnabled(n > 0 && !m_pastaFotos.isEmpty());
    m_gerar->setText(n > 0 ? tl("Gerar ", "Create ") + plural(n, tl("carômetro", "photo roster"), tl("carômetros", "photo rosters"))
                           : tl("Gerar carômetros", "Create photo rosters"));
    m_listaCelular->setEnabled(!m_lista.turmas.isEmpty());
    m_salvarSemFoto->setEnabled(m_semFoto->topLevelItemCount() > 0);
}

void Janela::gerar()
{
    const QString pasta = pastaDeSaida();
    struct Tarefa { Turma turma; QString arquivo; };
    QList<Tarefa> tarefas;
    QStringList nomes, existentes;
    int fotos = 0;
    for (const int i : marcadas()) {
        const Turma &t = m_lista.turmas[i];
        QString nome = nomeDoPdf(t.nome);
        for (int k = 2; nomes.contains(nome, Qt::CaseInsensitive); ++k)
            nome = nomeDoPdf(QStringLiteral("%1 (%2)").arg(t.nome).arg(k));
        nomes << nome;
        const QString arquivo = pasta + u'/' + nome;
        if (QFileInfo::exists(arquivo))
            existentes << nome;
        tarefas.append({t, arquivo});
        fotos += int(t.alunos.size());
    }
    if (!existentes.isEmpty()) {
        const QString quais = existentes.mid(0, 10).join(QLatin1String(", ")) + (existentes.size() > 10 ? QStringLiteral("…") : QString());
        QMessageBox m(QMessageBox::Question, tl("Gerar carômetros", "Create photo rosters"),
                      tl("Já existem na pasta: %1.\nSubstituir pelos novos?", "Already in the folder: %1.\nReplace with the new ones?").arg(quais), QMessageBox::NoButton, this);
        auto *sim = m.addButton(tl("Substituir", "Replace"), QMessageBox::AcceptRole);
        m.addButton(tl("Cancelar", "Cancel"), QMessageBox::RejectRole);
        m.exec();
        if (m.clickedButton() != sim)
            return;
    }
    if (!QDir().mkpath(pasta)) {
        QMessageBox::warning(this, tl("Gerar carômetros", "Create photo rosters"),
                             tl("Não foi possível criar a pasta %1.", "Could not create the folder %1.").arg(m_campoSaida->text()));
        return;
    }

    QProgressDialog progresso(tl("Gerando os carômetros…", "Creating the photo rosters…"), tl("Cancelar", "Cancel"), 0, fotos, this);
    progresso.setWindowTitle(tl("PicBinder Carômetro", "PicBinder Photo Roster"));
    progresso.setWindowModality(Qt::WindowModal);
    progresso.setMinimumDuration(0);
    progresso.setAutoClose(false);
    progresso.setAutoReset(false);
    progresso.setValue(0);

    std::atomic_int feitas = 0;
    std::atomic_bool cancelar = false;
    int prontos = 0;
    bool interrompido = false;  // fechar a barra de progresso também emite canceled()
    QStringList erros, ilegiveis;
    const Opcoes o = opcoes();
    QThread *t = QThread::create([&] {
        for (const Tarefa &tarefa : tarefas) {
            QString erro;
            const Carometro c(tarefa.turma, o);
            const bool ok = c.gravar(tarefa.arquivo, &erro, [&] {
                ++feitas;
                return !cancelar;
            });
            ilegiveis << c.ilegiveis();
            if (ok)
                ++prontos;
            else if (cancelar) {
                interrompido = true;
                break;
            }
            else
                erros << erro;
        }
    });
    connect(&progresso, &QProgressDialog::canceled, this, [&] { cancelar = true; });
    t->start();
    while (!t->wait(30)) {
        progresso.setValue(feitas);
        QApplication::processEvents();
    }
    delete t;
    progresso.close();

    QString texto = interrompido ? tl("Cancelado. ", "Canceled. ") : QString();
    texto += prontos == 1 ? tl("1 carômetro pronto em:", "1 photo roster saved to:") : tl("%1 carômetros prontos em:", "%1 photo rosters saved to:").arg(prontos);
    texto += u'\n' + m_campoSaida->text();
    if (!ilegiveis.isEmpty())
        texto += tl("\n\nFotos que não puderam ser lidas:\n", "\n\nPhotos that could not be read:\n") + ilegiveis.mid(0, 10).join(u'\n');
    if (!erros.isEmpty())
        texto += QStringLiteral("\n\n") + erros.mid(0, 5).join(u'\n');
    QMessageBox m(erros.isEmpty() && ilegiveis.isEmpty() ? QMessageBox::Information : QMessageBox::Warning,
                  tl("Gerar carômetros", "Create photo rosters"), texto, QMessageBox::NoButton, this);
    auto *abrir = prontos > 0 ? m.addButton(tl("Abrir a pasta", "Open folder"), QMessageBox::AcceptRole) : nullptr;
    m.addButton(tl("Fechar", "Close"), QMessageBox::RejectRole);
    m.exec();
    if (abrir && m.clickedButton() == abrir)
        QDesktopServices::openUrl(QUrl::fromLocalFile(pasta));
}

static bool salvar(QWidget *pai, const QString &arquivo, const QByteArray &dados)
{
    QSaveFile f(arquivo);
    if (f.open(QIODevice::WriteOnly) && f.write(dados) == dados.size() && f.commit())
        return true;
    QMessageBox::warning(pai, tl("Salvar", "Save"), tl("Não foi possível gravar: %1", "Could not save: %1").arg(f.errorString()));
    return false;
}

void Janela::salvarListaDoCelular()
{
    const QString f = QFileDialog::getSaveFileName(this, tl("Salvar a lista para o celular", "Save the list for the phone"),
                                                   QFileInfo(m_arquivo).absolutePath() + tl("/lista-celular.csv", "/phone-list.csv"),
                                                   tl("Lista (*.csv)", "List (*.csv)"));
    if (!f.isEmpty() && salvar(this, f, csvDoPicBinder(m_lista.turmas)))
        QMessageBox::information(this, tl("Salvar a lista para o celular", "Save the list for the phone"),
                                 tl("Lista salva. Mande o arquivo para o celular e importe no PicBinder:\nedição do botão › Modo › Lista › Importar arquivo.", "List saved. Send the file to the phone and import it in PicBinder:\nbutton settings › Mode › List › Import file."));
}

void Janela::salvarSemFoto()
{
    const QString f = QFileDialog::getSaveFileName(this, tl("Salvar a lista de quem está sem foto", "Save the list of students with no photo"),
                                                   QFileInfo(m_arquivo).absolutePath() + tl("/sem-foto.csv", "/no-photo.csv"),
                                                   tl("Lista (*.csv)", "List (*.csv)"));
    if (f.isEmpty())
        return;
    QList<Turma> faltam = m_lista.turmas;
    for (Turma &t : faltam)
        t.alunos.removeIf([](const Aluno &a) { return !a.foto.isEmpty(); });
    salvar(this, f, csvDoPicBinder(faltam));
}

void Janela::criarMenu()
{
    const auto abrir = [](const QString &url) { return [url] { QDesktopServices::openUrl(QUrl(url)); }; };
    QMenu *m = menuBar()->addMenu(tl("Aj&uda", "&Help"));
    m->addAction(tl("&Como usar", "How to &use"), QKeySequence(Qt::Key_F1), this, &Janela::ajuda);
    m->addAction(tl("&Tutorial com imagens", "Illustrated &tutorial"), this,
                 abrir(kProjeto + tl("/blob/main/docs/tutorial.pt-BR.md", "/blob/main/docs/tutorial.en.md")));
    m->addSeparator();
    m->addAction(tl("&Página do projeto", "&Project page"), this, abrir(kProjeto));
    m->addAction(QStringLiteral("Pic&Binder (Android)"), this, abrir(kPicBinder));
    m->addAction(QStringLiteral("PicBinder &Auto (Android)"), this, abrir(kPicBinderAuto));
    m->addSeparator();
    m->addAction(tl("&Licença MIT", "MIT &License"), this, &Janela::licenca);
    QAction *a = m->addAction(tl("&Sobre o %1", "Ab&out %1").arg(windowTitle()), this, &Janela::sobre);
    a->setMenuRole(QAction::AboutRole);
}

void Janela::sobre()
{
    const auto link = [](const QString &url, const QString &nome) {
        return QStringLiteral("<a href=\"%1\">%2</a>").arg(url, nome);
    };
    QMessageBox m(QMessageBox::NoIcon, tl("Sobre o %1", "About %1").arg(windowTitle()),
                  QStringLiteral("<h3>%1 %2</h3>").arg(windowTitle(), QStringLiteral(APP_VERSION))
                      + tl("<p>Gera o carômetro das turmas em PDF a partir da lista dos alunos e das fotos tiradas com o PicBinder.</p>",
                           "<p>Creates class photo rosters in PDF from the student list and the photos taken with PicBinder.</p>")
                      + tl("<p>Autor: %1 · Licença MIT<br>Copyright © 2026 Alexandre Ferreira</p>",
                           "<p>Author: %1 · MIT License<br>Copyright © 2026 Alexandre Ferreira</p>")
                            .arg(link(kAutor, QStringLiteral("Alexandre Ferreira")))
                      + QStringLiteral("<p>") + link(kProjeto, tl("Página do projeto", "Project page")) + QStringLiteral("</p><p>")
                      + link(kPicBinder, QStringLiteral("PicBinder"))
                      + tl(" – o app de fotos para Android<br>", " – the photo app for Android<br>")
                      + link(kPicBinderAuto, QStringLiteral("PicBinder Auto"))
                      + tl(" – digitaliza várias páginas sem tocar na tela (Android)</p>",
                           " – hands-free multi-page scanning (Android)</p>")
                      + tl("<p><small>Usa o Qt 6 (LGPL v3) e a fonte Liberation Sans (SIL OFL 1.1).</small></p>",
                           "<p><small>Uses Qt 6 (LGPL v3) and the Liberation Sans font (SIL OFL 1.1).</small></p>"),
                  QMessageBox::NoButton, this);
    m.setTextFormat(Qt::RichText);
    m.setTextInteractionFlags(Qt::TextBrowserInteraction);
    m.setIconPixmap(windowIcon().pixmap(64, 64));
    QPushButton *lic = m.addButton(tl("Licença", "License"), QMessageBox::ActionRole);
    // Abre por cima, sem fechar o "Sobre".
    lic->disconnect();
    connect(lic, &QPushButton::clicked, this, &Janela::licenca);
    QPushButton *fechar = m.addButton(tl("Fechar", "Close"), QMessageBox::RejectRole);
    m.setDefaultButton(fechar);
    m.setEscapeButton(fechar);
    m.exec();
}

void Janela::licenca()
{
    QFile f(QStringLiteral(":/LICENSE"));
    QString texto;
    if (f.open(QIODevice::ReadOnly))
        texto = QString::fromUtf8(f.readAll());
    QDialog d(QApplication::activeModalWidget() ? QApplication::activeModalWidget() : this);
    d.setWindowTitle(tl("Licença MIT", "MIT License"));
    auto *t = new QPlainTextEdit(texto);
    t->setReadOnly(true);
    t->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    auto *b = new QDialogButtonBox;
    b->addButton(tl("Fechar", "Close"), QDialogButtonBox::RejectRole);
    connect(b, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    auto *v = new QVBoxLayout(&d);
    v->addWidget(t);
    v->addWidget(b);
    // A maior linha da licença tem 86 letras; sobra espaço para a barra de rolagem.
    d.resize(QFontMetrics(t->font()).horizontalAdvance(QLatin1Char('m')) * 88 + 60, 480);
    d.exec();
}

void Janela::ajuda()
{
    QMessageBox m(QMessageBox::NoIcon, tl("Como usar", "How to use"),
                  tl("<h3>%2 %1</h3><p><b>1. Lista dos alunos.</b> Uma planilha do Excel (.xlsx), do LibreOffice (.ods) ou um .csv, com três colunas: matrícula (ou RE), nome e turma. A ordem das colunas não importa. Se as turmas estão em abas separadas, vale o nome da aba.</p><p><b>2. Fotos.</b> A pasta com as fotos. O programa acha cada aluno pela matrícula no nome da foto: <tt>902717.jpg</tt> ou <tt>2A_902717.jpg</tt>, como o PicBinder salva no modo Lista. As subpastas também contam. Se houver duas fotos do mesmo aluno, vale a mais nova.</p><p><b>3. Carômetros.</b> Marque as turmas e clique em Gerar: sai um PDF por turma (2A.pdf, 2B.pdf…), em A4 deitado, com oito fotos por página.</p><p><b>Sem foto.</b> A aba mostra quem ainda não tem foto. “Salvar esta lista” cria um .csv só com esses alunos, para importar no celular e fotografar depois.</p>",
                     "<h3>%2 %1</h3><p><b>1. Student list.</b> An Excel (.xlsx) or LibreOffice (.ods) spreadsheet, or a .csv, with three columns: student ID, name and class. The column order does not matter. If each class is on its own sheet, the sheet name is used.</p><p><b>2. Photos.</b> The folder with the photos. The program finds each student by the ID in the photo name: <tt>902717.jpg</tt> or <tt>2A_902717.jpg</tt>, as PicBinder saves them in List mode. Subfolders count too. If a student has two photos, the newest one is used.</p><p><b>3. Photo rosters.</b> Select the classes and click Create: you get one PDF per class (2A.pdf, 2B.pdf…), in landscape A4, with eight photos per page.</p><p><b>No photo.</b> This tab shows who still has no photo. “Save this list” creates a .csv with only those students, to import on the phone and photograph later.</p>")
                      .arg(QStringLiteral(APP_VERSION), windowTitle())
                      + tl("<p><b>Mais ajuda.</b> Na <a href=\"%1\">página do projeto no GitHub</a> há um <a href=\"%2\">tutorial com imagens</a>, do celular ao PDF, as soluções para os problemas mais comuns e as novas versões.</p>",
                           "<p><b>More help.</b> The <a href=\"%1\">project page on GitHub</a> has an <a href=\"%2\">illustrated tutorial</a>, from the phone to the PDF, solutions to common problems and new versions.</p>")
                            .arg(kProjeto, kProjeto + tl("/blob/main/docs/tutorial.pt-BR.md", "/blob/main/docs/tutorial.en.md")),
                  QMessageBox::NoButton, this);
    m.setTextInteractionFlags(Qt::TextBrowserInteraction);
    m.setTextFormat(Qt::RichText);
    m.addButton(tl("Fechar", "Close"), QMessageBox::AcceptRole);
    m.exec();
}
