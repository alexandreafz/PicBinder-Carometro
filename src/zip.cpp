#include "zip.h"

#include <QFile>
#include <array>

namespace {
constexpr qsizetype kMaximo = 512 * 1024 * 1024;

struct Huffman {
    std::array<quint16, 16> quantos{};
    std::array<quint16, 288> simbolos{};

    void montar(const quint8 *comprimentos, int n)
    {
        quantos.fill(0);
        for (int i = 0; i < n; ++i)
            ++quantos[comprimentos[i]];
        quantos[0] = 0;
        std::array<quint16, 16> inicio{};
        for (int i = 1; i < 15; ++i)
            inicio[i + 1] = inicio[i] + quantos[i];
        for (int i = 0; i < n; ++i)
            if (comprimentos[i])
                simbolos[inicio[comprimentos[i]]++] = quint16(i);
    }
};

struct Bits {
    const quint8 *p;
    qsizetype n;
    qsizetype pos = 0;
    quint32 reserva = 0;
    int nBits = 0;
    bool erro = false;

    int ler(int quantos)
    {
        while (nBits < quantos) {
            if (pos >= n) {
                erro = true;
                return 0;
            }
            reserva |= quint32(p[pos++]) << nBits;
            nBits += 8;
        }
        const int v = int(reserva & ((1u << quantos) - 1));
        reserva >>= quantos;
        nBits -= quantos;
        return v;
    }

    int simbolo(const Huffman &h)
    {
        int codigo = 0, primeiro = 0, indice = 0;
        for (int i = 1; i < 16; ++i) {
            codigo |= ler(1);
            if (erro)
                return -1;
            const int q = h.quantos[i];
            if (codigo - q < primeiro)
                return h.simbolos[indice + (codigo - primeiro)];
            indice += q;
            primeiro = (primeiro + q) << 1;
            codigo <<= 1;
        }
        erro = true;
        return -1;
    }
};

quint16 u16(const QByteArray &d, qsizetype i)
{
    return quint8(d[i]) | quint16(quint8(d[i + 1])) << 8;
}
quint32 u32(const QByteArray &d, qsizetype i)
{
    return u16(d, i) | quint32(u16(d, i + 2)) << 16;
}
} // namespace

QByteArray inflar(const QByteArray &entrada, qsizetype tamanho)
{
    static const quint16 baseComp[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
    static const quint8 extraComp[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
    static const quint16 baseDist[] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
    static const quint8 extraDist[] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

    if (tamanho < 0 || tamanho > kMaximo)
        return {};
    QByteArray saida;
    saida.reserve(tamanho);
    Bits b{reinterpret_cast<const quint8 *>(entrada.constData()), entrada.size()};

    bool ultimo = false;
    while (!ultimo && !b.erro) {
        ultimo = b.ler(1);
        const int tipo = b.ler(2);
        if (tipo == 0) {
            b.nBits = 0;
            b.reserva = 0;
            if (b.pos + 4 > b.n)
                return {};
            const int n = b.p[b.pos] | b.p[b.pos + 1] << 8;
            b.pos += 4;
            if (b.pos + n > b.n || saida.size() + n > tamanho)
                return {};
            saida.append(reinterpret_cast<const char *>(b.p + b.pos), n);
            b.pos += n;
            continue;
        }
        Huffman letras, distancias;
        quint8 comp[320] = {};
        if (tipo == 1) {
            for (int i = 0; i < 288; ++i)
                comp[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
            letras.montar(comp, 288);
            for (int i = 0; i < 30; ++i)
                comp[i] = 5;
            distancias.montar(comp, 30);
        } else if (tipo == 2) {
            static const quint8 ordem[] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
            const int nLetras = b.ler(5) + 257, nDist = b.ler(5) + 1, nComp = b.ler(4) + 4;
            if (nLetras > 286 || nDist > 30)
                return {};
            for (int i = 0; i < nComp; ++i)
                comp[ordem[i]] = quint8(b.ler(3));
            Huffman h;
            h.montar(comp, 19);
            std::fill(std::begin(comp), std::end(comp), quint8(0));
            for (int i = 0; i < nLetras + nDist;) {
                const int s = b.simbolo(h);
                if (s < 0)
                    return {};
                if (s < 16) {
                    comp[i++] = quint8(s);
                    continue;
                }
                quint8 valor = 0;
                int vezes;
                if (s == 16) {
                    if (i == 0)
                        return {};
                    valor = comp[i - 1];
                    vezes = 3 + b.ler(2);
                } else {
                    vezes = s == 17 ? 3 + b.ler(3) : 11 + b.ler(7);
                }
                if (i + vezes > nLetras + nDist)
                    return {};
                while (vezes--)
                    comp[i++] = valor;
            }
            letras.montar(comp, nLetras);
            distancias.montar(comp + nLetras, nDist);
        } else {
            return {};
        }
        for (;;) {
            int s = b.simbolo(letras);
            if (s < 0)
                return {};
            if (s < 256) {
                if (saida.size() >= tamanho)
                    return {};
                saida.append(char(s));
                continue;
            }
            if (s == 256)
                break;
            s -= 257;
            if (s >= 29)
                return {};
            const int n = baseComp[s] + b.ler(extraComp[s]);
            const int d = b.simbolo(distancias);
            if (d < 0 || d >= 30)
                return {};
            const qsizetype dist = baseDist[d] + b.ler(extraDist[d]);
            if (b.erro || dist > saida.size() || saida.size() + n > tamanho)
                return {};
            for (int i = 0; i < n; ++i)
                saida.append(saida.at(saida.size() - dist));
        }
    }
    return b.erro || saida.size() != tamanho ? QByteArray() : saida;
}

bool Zip::abrir(const QString &caminho)
{
    m_itens.clear();
    QFile f(caminho);
    if (!f.open(QIODevice::ReadOnly) || f.size() > kMaximo)
        return false;
    m_dados = f.readAll();
    // Fim do índice: nos últimos 64 KiB + 22 bytes.
    qsizetype fim = m_dados.size() - 22;
    const qsizetype limite = qMax<qsizetype>(0, fim - 65535);
    while (fim >= limite && u32(m_dados, fim) != 0x06054b50)
        --fim;
    if (fim < limite)
        return false;
    const int total = u16(m_dados, fim + 10);
    qsizetype p = u32(m_dados, fim + 16);
    for (int i = 0; i < total; ++i) {
        if (p + 46 > m_dados.size() || u32(m_dados, p) != 0x02014b50)
            return false;
        const int nNome = u16(m_dados, p + 28);
        if (p + 46 + nNome > m_dados.size())
            return false;
        m_itens.insert(QString::fromUtf8(m_dados.mid(p + 46, nNome)),
                       {u16(m_dados, p + 10), u32(m_dados, p + 20), u32(m_dados, p + 24), u32(m_dados, p + 42)});
        p += 46 + nNome + u16(m_dados, p + 30) + u16(m_dados, p + 32);
    }
    return true;
}

QByteArray Zip::ler(const QString &nome) const
{
    const auto it = m_itens.constFind(nome);
    if (it == m_itens.constEnd())
        return {};
    const qsizetype p = it->posicao;
    if (p + 30 > m_dados.size() || u32(m_dados, p) != 0x04034b50)
        return {};
    const qsizetype inicio = p + 30 + u16(m_dados, p + 26) + u16(m_dados, p + 28);
    if (inicio + qsizetype(it->compactado) > m_dados.size())
        return {};
    const QByteArray bruto = m_dados.mid(inicio, it->compactado);
    if (it->metodo == 0)
        return bruto;
    return it->metodo == 8 ? inflar(bruto, it->tamanho) : QByteArray();
}
