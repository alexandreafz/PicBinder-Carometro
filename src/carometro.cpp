#include "carometro.h"

#include "idioma.h"
#include <QBuffer>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QImageReader>
#include <QPainter>
#include <QPainterPath>
#include <QPdfWriter>
#include <QRegularExpression>
#include <QSaveFile>
#include <algorithm>

static void iniciarRecursos() { Q_INIT_RESOURCE(fonte); }

// Medidas em pontos (1/72"), tiradas do PDF modelo; desenho em 1/720".
namespace {
constexpr double K = 10;
constexpr double kLargura = 841.89, kAltura = 595.28;
constexpr double kEsquerda = 43.0, kColuna = 177.8, kVao = 15.0;
constexpr double kFotoL = 150.0, kFotoA = 187.5;
constexpr double kTopoPrimeira = 100.5, kTopoOutras = 27.5, kPasso = 238.6;
constexpr double kTituloBase = 78.6, kNomeTopo = 9.5, kNomeLinha = 13.5;

QFont fonte(double pontos)
{
    // Fonte embutida (livre, com as medidas da Arial do modelo): o PDF sai
    // igual em qualquer computador.
    static const QString familia = [] {
        iniciarRecursos();
        const QStringList f = QFontDatabase::applicationFontFamilies(
            QFontDatabase::addApplicationFont(QStringLiteral(":/LiberationSans-Bold.ttf")));
        return f.isEmpty() ? QStringLiteral("Arial") : f.first();
    }();
    QFont f(familia);
    f.setStyleHint(QFont::SansSerif);
    f.setBold(true);
    f.setHintingPreference(QFont::PreferNoHinting);
    f.setPixelSize(qRound(pontos * K));
    return f;
}

QStringList quebrar(const QString &texto, const QFontMetricsF &m, double largura)
{
    QStringList linhas;
    QString atual;
    for (const QString &palavra : texto.split(u' ', Qt::SkipEmptyParts)) {
        const QString junto = atual.isEmpty() ? palavra : atual + u' ' + palavra;
        if (atual.isEmpty() || m.horizontalAdvance(junto) <= largura) {
            atual = junto;
        } else {
            linhas << atual;
            atual = palavra;
        }
    }
    if (!atual.isEmpty())
        linhas << atual;
    return linhas;
}

void escreverNome(QPainter &p, const QString &nome, double x, double y)
{
    const double largura = kColuna * K;
    QStringList linhas;
    QFont f;
    // Nome muito comprido: diminui a letra até caber em duas linhas.
    for (double t = 12; t >= 7; t -= 0.5) {
        f = fonte(t);
        const QFontMetricsF m(f);
        linhas = quebrar(nome, m, largura);
        const bool cabe = std::all_of(linhas.begin(), linhas.end(),
                                      [&](const QString &l) { return m.horizontalAdvance(l) <= largura; });
        if (linhas.size() <= 2 && cabe)
            break;
    }
    const QFontMetricsF m(f);
    if (linhas.size() > 2)
        linhas = {linhas[0], linhas.mid(1).join(u' ')};
    p.setFont(f);
    p.setPen(Qt::black);
    for (int i = 0; i < linhas.size(); ++i) {
        const QString l = m.elidedText(linhas[i], Qt::ElideRight, largura + 1);
        p.drawText(QPointF((x + kColuna / 2) * K - m.horizontalAdvance(l) / 2, (y + 10.9 + i * kNomeLinha) * K), l);
    }
}

// A foto já girada (EXIF), reduzida e recortada no centro para 4:5.
QImage carregar(const QString &arquivo, const QSize &alvo)
{
    QImageReader r(arquivo);
    r.setAutoTransform(true);
    const QSize original = r.size();
    if (original.isValid()) {
        const bool deitada = r.transformation() & QImageIOHandler::TransformationRotate90;
        const QSize cobre = (deitada ? original.transposed() : original).scaled(alvo, Qt::KeepAspectRatioByExpanding);
        if (cobre.width() < original.width() + original.height())
            r.setScaledSize(deitada ? cobre.transposed() : cobre);
    }
    QImage img = r.read();
    if (img.isNull())
        return img;
    // Corta na proporção certa mesmo se o leitor não reduziu.
    QSize corte = alvo.scaled(img.size(), Qt::KeepAspectRatio);
    img = img.copy((img.width() - corte.width()) / 2, (img.height() - corte.height()) / 2, corte.width(), corte.height());
    if (img.width() > alvo.width())
        img = img.scaled(alvo, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    if (img.hasAlphaChannel()) {
        QImage fundo(img.size(), QImage::Format_RGB32);
        fundo.fill(Qt::white);
        QPainter p(&fundo);
        p.drawImage(0, 0, img);
        p.end();
        return fundo;
    }
    return img.convertToFormat(QImage::Format_RGB32);
}

void desenharSemFoto(QPainter &p, const QRectF &r)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(r, QColor(0xEC, 0xEE, 0xF1));
    p.setClipRect(r);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xC3, 0xC8, 0xD0));
    const double w = r.width();
    const QPointF c = r.center();
    p.drawEllipse(QPointF(c.x(), c.y() - w * 0.14), w * 0.17, w * 0.20);
    p.drawEllipse(QPointF(c.x(), c.y() + w * 0.50), w * 0.34, w * 0.36);
    p.setPen(QColor(0x5A, 0x61, 0x6B));
    p.setFont(fonte(10));
    p.drawText(QRectF(r.left(), r.top() + 6 * K, w, 16 * K), Qt::AlignCenter, tl("Sem foto", "No photo"));
    p.restore();
}
} // namespace

QString Opcoes::tituloDa(const QString &turma) const
{
    static const QRegularExpression lugar(QStringLiteral("\\{(turma|class)\\}"), QRegularExpression::CaseInsensitiveOption);
    QString t = titulo;
    const auto m = lugar.match(t);
    return m.hasMatch() ? t.replace(m.capturedStart(), m.capturedLength(), turma) : t;
}

Carometro::Carometro(const Turma &turma, const Opcoes &opcoes) : m_turma(turma), m_opcoes(opcoes)
{
    auto &a = m_turma.alunos;
    if (!opcoes.mostrarSemFoto)
        a.removeIf([](const Aluno &x) { return x.foto.isEmpty(); });
    if (opcoes.alfabetica)
        std::stable_sort(a.begin(), a.end(), [](const Aluno &x, const Aluno &y) {
            return normalizar(QString(x.nome).replace(u' ', u'0')) < normalizar(QString(y.nome).replace(u' ', u'0'));
        });
}

int Carometro::paginas() const
{
    return qMax(1, int((m_turma.alunos.size() + kPorPagina - 1) / kPorPagina));
}

bool Carometro::desenhar(QPainter &p, int n, const QSize &fotoPx, const std::function<bool()> &passo) const
{
    p.setRenderHints(QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    if (n == 0) {
        QFont f = fonte(24);
        const QString t = m_opcoes.tituloDa(m_turma.nome);
        p.setPen(Qt::black);
        p.setFont(f);
        p.drawText(QPointF(kEsquerda * K, kTituloBase * K),
                   QFontMetricsF(f).elidedText(t, Qt::ElideRight, (kLargura - 2 * kEsquerda) * K));
    }
    const double topo = n == 0 ? kTopoPrimeira : kTopoOutras;
    for (int i = 0; i < kPorPagina; ++i) {
        const int q = n * kPorPagina + i;
        if (q >= m_turma.alunos.size())
            break;
        const Aluno &a = m_turma.alunos[q];
        const double x = kEsquerda + (i % 4) * (kColuna + kVao);
        const double y = topo + (i / 4) * kPasso;
        const QRectF r((x + (kColuna - kFotoL) / 2) * K, y * K, kFotoL * K, kFotoA * K);
        const QImage foto = a.foto.isEmpty() ? QImage() : carregar(a.foto, fotoPx);
        if (foto.isNull()) {
            if (!a.foto.isEmpty() && !m_ilegiveis.contains(a.foto))
                m_ilegiveis << a.foto;
            desenharSemFoto(p, r);
        } else {
            p.drawImage(r, foto);
        }
        escreverNome(p, a.nome, x, y + kFotoA + kNomeTopo);
        if (passo && !passo())
            return false;
    }
    return true;
}

QImage Carometro::pagina(int n, int largura) const
{
    const double escala = largura / (kLargura * K);
    QImage img(largura, qRound(kAltura * K * escala), QImage::Format_RGB32);
    img.fill(Qt::white);
    QPainter p(&img);
    p.scale(escala, escala);
    desenhar(p, n, QSize(qRound(kFotoL * K * escala), qRound(kFotoA * K * escala)), {});
    return img;
}

bool Carometro::gravar(const QString &arquivo, QString *erro, const std::function<bool()> &passo) const
{
    m_ilegiveis.clear();
    QBuffer buffer;
    buffer.open(QIODevice::WriteOnly);
    {
        QPdfWriter pdf(&buffer);
        pdf.setResolution(int(72 * K));
        pdf.setPageLayout(QPageLayout(QPageSize(QPageSize::A4), QPageLayout::Landscape, QMarginsF(), QPageLayout::Point));
        pdf.setTitle(m_opcoes.tituloDa(m_turma.nome));
        pdf.setCreator(QStringLiteral("PicBinder Carometro " APP_VERSION));
        QPainter p;
        if (!p.begin(&pdf)) {
            *erro = tl("Não foi possível criar o PDF.", "Could not create the PDF.");
            return false;
        }
        for (int n = 0; n < paginas(); ++n) {
            if (n > 0)
                pdf.newPage();
            // 210 pontos por polegada: boa impressão sem pesar.
            if (!desenhar(p, n, QSize(440, 550), passo))
                return false;
        }
    }
    // Só troca o PDF antigo depois de gravar o novo inteiro.
    QSaveFile f(arquivo);
    if (!f.open(QIODevice::WriteOnly) || f.write(buffer.data()) != buffer.size() || !f.commit()) {
        *erro = tl("Não foi possível gravar %1: %2\nSe o PDF estiver aberto em outro programa, feche e tente de novo.", "Could not save %1: %2\nIf the PDF is open in another program, close it and try again.")
                    .arg(arquivo, f.errorString());
        return false;
    }
    return true;
}

QString nomeDoPdf(const QString &turma)
{
    static const QRegularExpression proibidos(QStringLiteral("[\\\\/:*?\"<>|\\x00-\\x1f]+"));
    static const QRegularExpression reservado(QStringLiteral("^(con|prn|aux|nul|com\\d|lpt\\d)$"), QRegularExpression::CaseInsensitiveOption);
    QString n = QString(turma).replace(proibidos, QStringLiteral("-")).simplified();
    while (n.endsWith(u'.') || n.startsWith(u'.'))
        n = n.endsWith(u'.') ? n.chopped(1) : n.mid(1);
    if (n.isEmpty() || reservado.match(n).hasMatch())
        n.prepend(tl("Turma ", "Class "));
    return n.left(100).trimmed() + QLatin1String(".pdf");
}
