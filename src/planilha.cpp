#include "planilha.h"
#include "idioma.h"
#include "zip.h"

#include <QFile>
#include <QFileInfo>
#include <QStringDecoder>
#include <QXmlStreamReader>
#include <cmath>

namespace {
constexpr int kMaxColunas = 100;
constexpr int kMaxLinhas = 50000;

// 902717.0 e 9.02717E5 -> "902717" (a matrícula costuma ser número na planilha).
QString numero(const QString &texto)
{
    bool ok = false;
    const double v = texto.toDouble(&ok);
    if (ok && std::floor(v) == v && std::abs(v) < 1e15)
        return QString::number(v, 'f', 0);
    return texto;
}

void limparFim(QList<QStringList> &linhas)
{
    while (!linhas.isEmpty() && linhas.last().join(QString()).trimmed().isEmpty())
        linhas.removeLast();
}

void por(QStringList &linha, int coluna, const QString &valor)
{
    if (coluna < 0 || coluna >= kMaxColunas)
        return;
    while (linha.size() <= coluna)
        linha.append(QString());
    linha[coluna] = valor;
}

// "BC12" -> 54 (coluna, a partir de 0).
int colunaDe(QStringView ref)
{
    int c = 0;
    for (const QChar ch : ref) {
        if (ch < u'A' || ch > u'Z')
            break;
        c = c * 26 + (ch.unicode() - 'A' + 1);
        if (c > 20000)
            return -1;
    }
    return c - 1;
}

// Texto de <si> ou <is>: junta os trechos <t>, sem a leitura fonética <rPh>.
QString textoRico(QXmlStreamReader &x, QLatin1StringView fim)
{
    QString t;
    while (!x.atEnd()) {
        x.readNext();
        if (x.isEndElement() && x.name() == fim)
            break;
        if (x.isStartElement()) {
            if (x.name() == QLatin1String("rPh"))
                x.skipCurrentElement();
            else if (x.name() == QLatin1String("t"))
                t += x.readElementText(QXmlStreamReader::IncludeChildElements);
        }
    }
    return t;
}

QList<Folha> lerXlsx(const Zip &z, QString *erro)
{
    QStringList textos;
    {
        QXmlStreamReader x(z.ler(QStringLiteral("xl/sharedStrings.xml")));
        while (!x.atEnd())
            if (x.readNext() == QXmlStreamReader::StartElement && x.name() == QLatin1String("si"))
                textos << textoRico(x, QLatin1StringView("si"));
    }
    QHash<QString, QString> alvos;
    {
        QXmlStreamReader x(z.ler(QStringLiteral("xl/_rels/workbook.xml.rels")));
        while (!x.atEnd())
            if (x.readNext() == QXmlStreamReader::StartElement && x.name() == QLatin1String("Relationship")) {
                QString alvo = x.attributes().value(QLatin1String("Target")).toString();
                alvo = alvo.startsWith(u'/') ? alvo.mid(1) : QStringLiteral("xl/") + alvo;
                alvos.insert(x.attributes().value(QLatin1String("Id")).toString(), alvo);
            }
    }
    QList<Folha> folhas;
    QXmlStreamReader livro(z.ler(QStringLiteral("xl/workbook.xml")));
    while (!livro.atEnd()) {
        if (livro.readNext() != QXmlStreamReader::StartElement || livro.name() != QLatin1String("sheet"))
            continue;
        const auto a = livro.attributes();
        const auto estado = a.value(QLatin1String("state"));
        if (!estado.isEmpty() && estado != QLatin1String("visible"))
            continue;
        QString id;
        for (const auto &at : a)
            if (at.name() == QLatin1String("id"))
                id = at.value().toString();
        Folha f;
        f.nome = a.value(QLatin1String("name")).toString();

        QXmlStreamReader x(z.ler(alvos.value(id)));
        QStringList linha;
        int coluna = -1;
        QString tipo, valor;
        while (!x.atEnd()) {
            x.readNext();
            if (x.isStartElement()) {
                const auto n = x.name();
                if (n == QLatin1String("row")) {
                    // Linhas em branco não aparecem no arquivo: mantém a conta.
                    const int r = x.attributes().value(QLatin1String("r")).toInt();
                    if (r > kMaxLinhas)
                        break;
                    while (r > 0 && f.linhas.size() < r - 1)
                        f.linhas.append(QStringList());
                    linha.clear();
                    coluna = -1;
                } else if (n == QLatin1String("c")) {
                    const auto ref = x.attributes().value(QLatin1String("r"));
                    coluna = ref.isEmpty() ? coluna + 1 : colunaDe(ref);
                    tipo = x.attributes().value(QLatin1String("t")).toString();
                    valor.clear();
                } else if (n == QLatin1String("v")) {
                    valor = x.readElementText();
                    if (tipo == QLatin1String("s"))
                        valor = textos.value(valor.toInt());
                    else if (tipo.isEmpty() || tipo == QLatin1String("n"))
                        valor = numero(valor);
                } else if (n == QLatin1String("is")) {
                    valor = textoRico(x, QLatin1StringView("is"));
                }
            } else if (x.isEndElement()) {
                if (x.name() == QLatin1String("c"))
                    por(linha, coluna, valor.simplified());
                else if (x.name() == QLatin1String("row"))
                    f.linhas.append(linha);
            }
        }
        limparFim(f.linhas);
        if (!f.linhas.isEmpty())
            folhas << f;
    }
    if (folhas.isEmpty())
        *erro = tl("A planilha está vazia ou não foi possível ler.", "The spreadsheet is empty or could not be read.");
    return folhas;
}

QList<Folha> lerOds(const Zip &z, QString *erro)
{
    QList<Folha> folhas;
    QXmlStreamReader x(z.ler(QStringLiteral("content.xml")));
    const QLatin1String nsT("urn:oasis:names:tc:opendocument:xmlns:table:1.0");
    const QLatin1String nsO("urn:oasis:names:tc:opendocument:xmlns:office:1.0");
    Folha f;
    QStringList linha;
    int coluna = 0, repetir = 1;
    while (!x.atEnd()) {
        x.readNext();
        if (x.isStartElement() && x.namespaceUri() == nsT) {
            if (x.name() == QLatin1String("table")) {
                f = Folha();
                f.nome = x.attributes().value(nsT, QLatin1String("name")).toString();
            } else if (x.name() == QLatin1String("table-row")) {
                linha.clear();
                coluna = 0;
                repetir = qMax(1, x.attributes().value(nsT, QLatin1String("number-rows-repeated")).toInt());
            } else if (x.name() == QLatin1String("table-cell") || x.name() == QLatin1String("covered-table-cell")) {
                const auto a = x.attributes();
                const int vezes = qMax(1, a.value(nsT, QLatin1String("number-columns-repeated")).toInt());
                const bool ehNumero = a.value(nsO, QLatin1String("value-type")) == QLatin1String("float");
                const QString bruto = a.value(nsO, QLatin1String("value")).toString();
                QString texto;
                for (int nivel = 1; nivel > 0 && !x.atEnd();) {
                    x.readNext();
                    if (x.isStartElement()) {
                        if (x.name() == QLatin1String("annotation")) {
                            x.skipCurrentElement();
                            continue;
                        }
                        ++nivel;
                        if (x.name() == QLatin1String("p") && !texto.isEmpty())
                            texto += u' ';
                        else if (x.name() == QLatin1String("s"))
                            texto += u' ';
                    } else if (x.isEndElement()) {
                        --nivel;
                    } else if (x.isCharacters()) {
                        texto += x.text();
                    }
                }
                const QString valor = (ehNumero ? numero(bruto) : texto).simplified();
                if (!valor.isEmpty())
                    for (int i = 0; i < vezes && coluna + i < kMaxColunas; ++i)
                        por(linha, coluna + i, valor);
                coluna = qMin(coluna + vezes, kMaxColunas);
            }
        } else if (x.isEndElement() && x.namespaceUri() == nsT) {
            if (x.name() == QLatin1String("table-row")) {
                // As linhas em branco do fim vêm "repetidas" um milhão de vezes.
                const int n = linha.isEmpty() ? qMin(repetir, 1000) : repetir;
                for (int i = 0; i < n && f.linhas.size() < kMaxLinhas; ++i)
                    f.linhas.append(linha);
            } else if (x.name() == QLatin1String("table")) {
                limparFim(f.linhas);
                if (!f.linhas.isEmpty())
                    folhas << f;
            }
        }
    }
    if (folhas.isEmpty())
        *erro = tl("A planilha está vazia ou não foi possível ler.", "The spreadsheet is empty or could not be read.");
    return folhas;
}
} // namespace

QList<QStringList> lerCsv(const QByteArray &dados)
{
    // UTF-8 (com ou sem BOM), UTF-16 com BOM ou, se não for, o do Windows.
    QString t;
    QStringDecoder utf8(QStringDecoder::Utf8);
    if (dados.startsWith("\xff\xfe") || dados.startsWith("\xfe\xff")) {
        t = QStringDecoder(QStringDecoder::Utf16)(dados);
    } else {
        t = utf8(dados);
        if (utf8.hasError())
            t = QString::fromLatin1(dados);
    }
    if (t.startsWith(QChar(0xFEFF)))
        t.remove(0, 1);

    // O separador é o mais frequente na primeira linha com texto.
    qsizetype ini = 0;
    while (ini < t.size() && t[ini].isSpace() && t[ini] != u'\t')
        ++ini;
    qsizetype fim = t.indexOf(u'\n', ini);
    const QStringView primeira = QStringView(t).mid(ini, fim < 0 ? -1 : fim - ini);
    QChar sep = u';';
    qsizetype maior = primeira.count(u';');
    for (const QChar c : {QChar(u'\t'), QChar(u',')})
        if (primeira.count(c) > maior) {
            maior = primeira.count(c);
            sep = c;
        }

    QList<QStringList> linhas;
    QStringList linha;
    QString campo;
    bool aspas = false;
    const auto fecharCampo = [&] {
        linha << campo.simplified();
        campo.clear();
    };
    for (qsizetype i = 0; i < t.size(); ++i) {
        const QChar c = t[i];
        if (aspas) {
            if (c == u'"' && i + 1 < t.size() && t[i + 1] == u'"') {
                campo += u'"';
                ++i;
            } else if (c == u'"') {
                aspas = false;
            } else {
                campo += c;
            }
        } else if (c == u'"' && campo.trimmed().isEmpty()) {
            campo.clear();
            aspas = true;
        } else if (c == sep) {
            fecharCampo();
        } else if (c == u'\n' || c == u'\r') {
            if (c == u'\r' && i + 1 < t.size() && t[i + 1] == u'\n')
                ++i;
            fecharCampo();
            linhas << linha;
            linha.clear();
        } else {
            campo += c;
        }
    }
    fecharCampo();
    linhas << linha;
    limparFim(linhas);
    return linhas;
}

QList<Folha> lerPlanilha(const QString &caminho, QString *erro)
{
    QString semUso;
    if (!erro)
        erro = &semUso;
    erro->clear();
    QFile f(caminho);
    if (!f.open(QIODevice::ReadOnly)) {
        *erro = tl("Não foi possível abrir o arquivo: %1", "Could not open the file: %1").arg(f.errorString());
        return {};
    }
    const QByteArray comeco = f.peek(8);
    // Pelo conteúdo, não pela extensão (há .xls que é .xlsx e vice-versa).
    if (comeco.startsWith("\xd0\xcf\x11\xe0")) {
        *erro = tl("Este arquivo é do Excel antigo (.xls) ou tem senha.\nAbra no Excel ou no LibreOffice e salve como .xlsx, .ods ou .csv, sem senha.", "This file is from an old Excel version (.xls) or has a password.\nOpen it in Excel or LibreOffice and save it as .xlsx, .ods or .csv, with no password.");
        return {};
    }
    if (comeco.startsWith("PK")) {
        f.close();
        Zip z;
        if (z.abrir(caminho)) {
            if (z.tem(QStringLiteral("xl/workbook.xml")))
                return lerXlsx(z, erro);
            if (z.tem(QStringLiteral("content.xml")))
                return lerOds(z, erro);
        }
        *erro = tl("O arquivo não é uma planilha do Excel (.xlsx) nem do LibreOffice (.ods), ou está estragado.", "The file is not an Excel (.xlsx) or LibreOffice (.ods) spreadsheet, or it is damaged.");
        return {};
    }
    if (f.size() > 50 * 1024 * 1024) {
        *erro = tl("O arquivo é grande demais para uma lista de alunos.", "The file is too big for a student list.");
        return {};
    }
    const QByteArray dados = f.readAll();
    if (dados.left(1000).contains('\0') && !dados.startsWith("\xff\xfe") && !dados.startsWith("\xfe\xff")) {
        *erro = tl("O arquivo não é uma lista. Use .xlsx, .ods ou .csv.", "The file is not a list. Use .xlsx, .ods or .csv.");
        return {};
    }
    Folha folha{QFileInfo(caminho).completeBaseName(), lerCsv(dados)};
    if (folha.linhas.isEmpty()) {
        *erro = tl("A lista está vazia.", "The list is empty.");
        return {};
    }
    return {folha};
}
