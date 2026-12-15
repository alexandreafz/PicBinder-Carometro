#pragma once
#include "idioma.h"
#include "lista.h"
#include <QImage>
#include <functional>

class QPainter;

struct Opcoes {
    QString titulo = tl("Carômetro do {turma}", "Photo Roster – {class}");
    QString tituloDa(const QString &turma) const;  // troca {turma} ou {class}
    bool mostrarSemFoto = true;   // quadro "Sem foto" no lugar; senão, fica de fora
    bool alfabetica = false;      // senão, na ordem da lista
};

// Desenho igual ao modelo: A4 deitado, 4 colunas, 2 linhas por página,
// foto 4:5 recortada no centro e o nome em negrito embaixo.
class Carometro {
public:
    static constexpr int kPorPagina = 8;

    Carometro(const Turma &turma, const Opcoes &opcoes);
    int paginas() const;
    // Uma página em imagem (a prévia da janela).
    QImage pagina(int n, int largura) const;
    // Grava o PDF. `passo` é chamado a cada foto; devolvendo false, cancela.
    bool gravar(const QString &arquivo, QString *erro, const std::function<bool()> &passo = {}) const;
    const QStringList &ilegiveis() const { return m_ilegiveis; }

private:
    bool desenhar(QPainter &p, int n, const QSize &fotoPx, const std::function<bool()> &passo) const;
    Turma m_turma;
    Opcoes m_opcoes;
    mutable QStringList m_ilegiveis;
};

// "2º A/B" -> "2º A-B.pdf": nome que serve no Linux e no Windows.
QString nomeDoPdf(const QString &turma);
