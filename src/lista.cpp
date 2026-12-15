#include "lista.h"

#include "idioma.h"
#include <QFileInfo>
#include <QHash>
#include <QRegularExpression>
#include <QSet>
#include <algorithm>

int Turma::semFoto() const
{
    return int(std::count_if(alunos.begin(), alunos.end(), [](const Aluno &a) { return a.foto.isEmpty(); }));
}

int ListaLida::total() const
{
    int n = 0;
    for (const Turma &t : turmas)
        n += int(t.alunos.size());
    return n;
}

QString normalizar(const QString &texto)
{
    QString r;
    for (const QChar c : texto.normalized(QString::NormalizationForm_KD))
        if (c.isLetterOrNumber())
            r += c.toLower();
    return r;
}

QString chaveDaMatricula(const QString &texto)
{
    QString r = normalizar(texto);
    qsizetype i = 0;
    while (i < r.size() - 1 && r[i] == u'0')
        ++i;
    return r.mid(i);
}

bool ehTituloDeMatricula(const QString &texto)
{
    static const QSet<QString> nomes{
        QStringLiteral("matricula"), QStringLiteral("re"), QStringLiteral("ra"), QStringLiteral("rm"),
        QStringLiteral("mat"), QStringLiteral("registro"), QStringLiteral("registroescolar"),
        QStringLiteral("codigo"), QStringLiteral("cracha"), QStringLiteral("inscricao"),
        QStringLiteral("numerodematricula"), QStringLiteral("nmatricula"), QStringLiteral("nodematricula"),
        QStringLiteral("matriculare"), QStringLiteral("rematricula"),
        // Inglês
        QStringLiteral("id"), QStringLiteral("studentid"), QStringLiteral("studentnumber"), QStringLiteral("idnumber"),
        QStringLiteral("studentidnumber"), QStringLiteral("code"), QStringLiteral("badge")};
    return nomes.contains(normalizar(texto));
}

bool menorNatural(const QString &a, const QString &b)
{
    const QString x = a.toUpper(), y = b.toUpper();
    qsizetype i = 0, j = 0;
    while (i < x.size() && j < y.size()) {
        if (x[i].isDigit() && y[j].isDigit()) {
            const auto numero = [](const QString &s, qsizetype &k) {
                const qsizetype ini = k;
                while (k < s.size() && s[k].isDigit())
                    ++k;
                return QStringView(s).mid(ini, k - ini).toULongLong();
            };
            const auto n = numero(x, i), m = numero(y, j);
            if (n != m)
                return n < m;
        } else if (x[i] != y[j]) {
            return QString::localeAwareCompare(x.mid(i), y.mid(j)) < 0;
        } else {
            ++i;
            ++j;
        }
    }
    return x.size() - i < y.size() - j;
}

static Colunas pelosTitulos(const Folha &f)
{
    for (int l = 0; l < qMin<qsizetype>(20, f.linhas.size()); ++l) {
        Colunas c;
        c.titulo = l;
        int nomeParecido = -1, turmaParecida = -1, matParecida = -1;
        const QStringList &linha = f.linhas[l];
        for (int i = 0; i < linha.size(); ++i) {
            const QString t = normalizar(linha[i]);
            if (t.isEmpty() || t.size() > 40)
                continue;
            if (c.matricula < 0 && ehTituloDeMatricula(linha[i]))
                c.matricula = i;
            else if (matParecida < 0 && t.contains(QLatin1String("matricula")))
                matParecida = i;
            else if (c.nome < 0 && (t == QLatin1String("nome") || t == QLatin1String("nomecompleto") || t == QLatin1String("name") || t == QLatin1String("fullname") || t == QLatin1String("studentname")))
                c.nome = i;
            else if (nomeParecido < 0 && (t.startsWith(QLatin1String("nome")) || t.contains(QLatin1String("aluno")) || t.contains(QLatin1String("estudante")) || t == QLatin1String("student") || t == QLatin1String("students")))
                nomeParecido = i;
            else if (c.turma < 0 && (t == QLatin1String("turma") || t == QLatin1String("class")))
                c.turma = i;
            else if (turmaParecida < 0 && (t.contains(QLatin1String("turma")) || t == QLatin1String("classe") || t == QLatin1String("sala") || t == QLatin1String("serie")
                                           || t == QLatin1String("classname") || t == QLatin1String("classroom") || t == QLatin1String("homeroom")
                                           || t == QLatin1String("group") || t == QLatin1String("grade")))
                turmaParecida = i;
        }
        if (c.matricula < 0)
            c.matricula = matParecida;
        if (c.nome < 0)
            c.nome = nomeParecido;
        if (c.turma < 0)
            c.turma = turmaParecida;
        if (c.completa())
            return c;
    }
    return {};
}

static Colunas peloConteudo(const Folha &f)
{
    static const QRegularExpression soLetras(QStringLiteral("^[\\p{L}\\p{M}' .\\-]{5,}$"));
    static const QRegularExpression comEspaco(QStringLiteral("\\S\\s+\\S"));
    qsizetype colunas = 0;
    for (const auto &l : f.linhas)
        colunas = qMax(colunas, l.size());
    Colunas c;
    double melhorMat = 0.6, melhorNome = 0.6, melhorTurma = 0.6;
    QList<double> notaTurma(colunas, 0);
    for (int i = 0; i < colunas; ++i) {
        int n = 0, mats = 0, nomes = 0, curtos = 0;
        QSet<QString> diferentes;
        for (const auto &l : f.linhas) {
            const QString v = l.value(i);
            if (v.isEmpty())
                continue;
            ++n;
            diferentes.insert(v);
            const QString k = normalizar(v);
            const auto digitos = std::count_if(k.begin(), k.end(), [](QChar ch) { return ch.isDigit(); });
            mats += k.size() >= 3 && digitos * 2 > k.size();
            nomes += soLetras.match(v).hasMatch() && comEspaco.match(v).hasMatch();
            curtos += v.size() <= 20;
        }
        if (n * 2 < f.linhas.size())
            continue;
        const double unicos = double(diferentes.size()) / n;
        if (mats * unicos / n > melhorMat) {
            melhorMat = mats * unicos / n;
            c.matricula = i;
        }
        if (nomes * unicos / n > melhorNome) {
            melhorNome = nomes * unicos / n;
            c.nome = i;
        }
        if (unicos <= 0.5)
            notaTurma[i] = double(curtos) / n;
    }
    for (int i = 0; i < colunas; ++i)
        if (i != c.matricula && i != c.nome && notaTurma[i] > melhorTurma) {
            melhorTurma = notaTurma[i];
            c.turma = i;
        }
    return c;
}

Colunas acharColunas(const Folha &folha)
{
    const Colunas c = pelosTitulos(folha);
    return c.completa() ? c : peloConteudo(folha);
}

ListaLida montarLista(const QList<Folha> &folhas, const QString &arquivo, const Colunas *escolhidas)
{
    static const QRegularExpression abaSemNome(QStringLiteral("^(planilha|sheet|plan|folha|página|tabela)[ _]*\\d*$"),
                                               QRegularExpression::CaseInsensitiveOption);
    ListaLida r;
    QHash<QString, int> onde;
    QSet<QString> vistos;
    for (const Folha &f : folhas) {
        Colunas c = acharColunas(f);
        if (escolhidas) {
            c.matricula = escolhidas->matricula;
            c.nome = escolhidas->nome;
            c.turma = escolhidas->turma;
        }
        if (!c.completa())
            continue;
        const QString daAba = abaSemNome.match(f.nome).hasMatch() ? QFileInfo(arquivo).completeBaseName() : f.nome;
        for (int l = c.titulo + 1; l < f.linhas.size(); ++l) {
            const QStringList &linha = f.linhas[l];
            Aluno a{linha.value(c.matricula).trimmed(), linha.value(c.nome).trimmed(),
                    c.turma >= 0 ? linha.value(c.turma).trimmed() : daAba, {}};
            // Título repetido no meio da lista (várias turmas coladas).
            if (ehTituloDeMatricula(a.matricula))
                continue;
            const QString chave = chaveDaMatricula(a.matricula);
            if (a.nome.isEmpty() && chave.isEmpty())
                continue;
            if (chave.isEmpty()) {
                // Sem matrícula e sem turma: é um rodapé, não um aluno.
                if (c.turma < 0 || a.turma.isEmpty())
                    continue;
                ++r.semMatricula;
            }
            if (a.nome.isEmpty())
                a.nome = a.matricula;
            if (a.turma.isEmpty())
                a.turma = tl("Sem turma", "No class");
            const QString turma = a.turma.toUpper();
            if (!chave.isEmpty()) {
                const QString id = turma + u'\n' + chave;
                if (vistos.contains(id)) {
                    ++r.repetidos;
                    continue;
                }
                vistos.insert(id);
            }
            auto it = onde.constFind(turma);
            if (it == onde.constEnd()) {
                it = onde.insert(turma, int(r.turmas.size()));
                r.turmas.append({a.turma, {}});
            }
            r.turmas[*it].alunos.append(a);
        }
    }
    std::stable_sort(r.turmas.begin(), r.turmas.end(),
                     [](const Turma &a, const Turma &b) { return menorNatural(a.nome, b.nome); });
    return r;
}

QByteArray csvDoPicBinder(const QList<Turma> &turmas)
{
    const auto campo = [](QString v) {
        if (v.contains(u';') || v.contains(u'"'))
            v = u'"' + v.replace(u'"', QLatin1String("\"\"")) + u'"';
        return v;
    };
    QString t = QChar(0xFEFF) + tl("RE;NOME;Turma\r\n", "ID;NAME;Class\r\n");
    for (const Turma &turma : turmas)
        for (const Aluno &a : turma.alunos)
            if (!a.matricula.isEmpty())
                t += campo(a.matricula) + u';' + campo(a.nome) + u';' + campo(a.turma) + QLatin1String("\r\n");
    return t.toUtf8();
}
