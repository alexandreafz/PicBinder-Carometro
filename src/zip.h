#pragma once
#include <QByteArray>
#include <QHash>
#include <QString>

// Leitor mínimo de .zip (o .xlsx e o .ods são arquivos zip com XML dentro).
// Sem dependências: assim o programa é o mesmo no Linux e no Windows.
class Zip {
public:
    bool abrir(const QString &caminho);
    bool tem(const QString &nome) const { return m_itens.contains(nome); }
    // Conteúdo descompactado; vazio se não existe ou está estragado.
    QByteArray ler(const QString &nome) const;

private:
    struct Item { quint16 metodo; quint32 compactado, tamanho, posicao; };
    QByteArray m_dados;
    QHash<QString, Item> m_itens;
};

// Descompacta DEFLATE puro (RFC 1951). Devolve vazio em caso de erro.
QByteArray inflar(const QByteArray &entrada, qsizetype tamanho);
