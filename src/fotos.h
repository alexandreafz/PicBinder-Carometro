#pragma once
#include "lista.h"
#include <QHash>

// Índice das fotos de uma pasta (e das subpastas) pela matrícula que está no
// nome do arquivo: 902717.jpg, 2A_902717.jpg, ana-lima-902717.jpg… Se o nome
// não tem a matrícula (PicBinder com "Usar o nome da pessoa"), vale a linha
// "RE: 902717" do .txt que o PicBinder salva junto da foto.
class Fotos {
public:
    void ler(const QString &pasta);
    int total() const { return m_total; }
    QString achar(const QString &matricula) const;
    // Preenche Aluno::foto em todas as turmas.
    void ligar(QList<Turma> &turmas) const;

private:
    struct Achada { QString caminho; int nivel; qint64 data; };
    void guardar(const QString &chave, const Achada &a);
    QHash<QString, Achada> m_porChave;
    int m_total = 0;
};
