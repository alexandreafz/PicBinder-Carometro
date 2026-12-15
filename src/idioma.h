#pragma once
#include <QString>

// Português ou inglês, escolhido no começo (idioma do sistema ou a opção salva).
namespace idioma {
inline bool ingles = false;
}

inline QString tl(const char *pt, const char *en)
{
    return QString::fromUtf8(idioma::ingles ? en : pt);
}
