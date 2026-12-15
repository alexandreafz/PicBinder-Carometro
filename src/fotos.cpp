#include "fotos.h"

#include <QDateTime>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

void Fotos::guardar(const QString &chave, const Achada &a)
{
    if (chave.isEmpty())
        return;
    const auto it = m_porChave.constFind(chave);
    // Melhor: nome mais exato; no empate, a foto mais nova.
    if (it != m_porChave.constEnd() && (it->nivel < a.nivel || (it->nivel == a.nivel && it->data >= a.data)))
        return;
    m_porChave.insert(chave, a);
}

void Fotos::ler(const QString &pasta)
{
    static const QRegularExpression separadores(QStringLiteral("[\\s_()\\[\\]\\-]+"));
    m_porChave.clear();
    m_total = 0;
    if (pasta.isEmpty())
        return;
    QDirIterator it(pasta, {QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"), QStringLiteral("*.png"), QStringLiteral("*.webp")},
                    QDir::Files | QDir::Readable, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QFileInfo f(it.next());
        ++m_total;
        const QString nome = f.completeBaseName();
        const qint64 data = f.lastModified().toMSecsSinceEpoch();
        const QString caminho = f.absoluteFilePath();
        guardar(chaveDaMatricula(nome), {caminho, 0, data});
        // Depois do prefixo do grupo: 2A_902717
        for (qsizetype p = nome.indexOf(u'_'); p >= 0; p = nome.indexOf(u'_', p + 1))
            guardar(chaveDaMatricula(nome.mid(p + 1)), {caminho, 1, data});
        // Um pedaço do nome. Os curtos ficam de fora: "902717 (2)" não é do 2.
        for (const QString &parte : nome.split(separadores, Qt::SkipEmptyParts))
            if (parte.size() >= 4)
                guardar(chaveDaMatricula(parte), {caminho, 2, data});

        QFile txt(f.path() + u'/' + nome + QLatin1String(".txt"));
        if (txt.exists() && txt.size() < 100000 && txt.open(QIODevice::ReadOnly)) {
            const QString texto = QString::fromUtf8(txt.readAll());
            for (const QString &linha : texto.split(u'\n')) {
                const qsizetype p = linha.indexOf(u':');
                if (p > 0 && ehTituloDeMatricula(linha.left(p)))
                    guardar(chaveDaMatricula(linha.mid(p + 1)), {caminho, 3, data});
            }
        }
    }
}

QString Fotos::achar(const QString &matricula) const
{
    const QString chave = chaveDaMatricula(matricula);
    return chave.isEmpty() ? QString() : m_porChave.value(chave).caminho;
}

void Fotos::ligar(QList<Turma> &turmas) const
{
    for (Turma &t : turmas)
        for (Aluno &a : t.alunos)
            a.foto = achar(a.matricula);
}
