#pragma once
#include "planilha.h"

struct Aluno {
    QString matricula;
    QString nome;
    QString turma;
    QString foto;  // caminho da foto; vazio = sem foto
};

struct Turma {
    QString nome;
    QList<Aluno> alunos;
    int semFoto() const;
};

struct Colunas {
    enum { Nenhuma = -1 };
    int titulo = Nenhuma;     // linha de títulos (Nenhuma = a lista não tem)
    int matricula = Nenhuma;
    int nome = Nenhuma;
    int turma = Nenhuma;      // Nenhuma = usa o nome da planilha (aba)
    bool completa() const { return matricula >= 0 && nome >= 0; }
};

// Acha as colunas pelos títulos (matrícula/RE, nome, turma) ou, sem título,
// pelo conteúdo.
Colunas acharColunas(const Folha &folha);

struct ListaLida {
    QList<Turma> turmas;      // em ordem: 1A, 1B… 2A… 10A
    int repetidos = 0;        // mesma matrícula duas vezes na mesma turma
    int semMatricula = 0;
    int total() const;
};

// `escolhidas`: colunas escolhidas na janela (vazio = achar em cada aba).
ListaLida montarLista(const QList<Folha> &folhas, const QString &arquivo, const Colunas *escolhidas = nullptr);

// Sem acentos, minúsculas, só letras e números.
QString normalizar(const QString &texto);
// Para comparar matrículas: normalizada e sem zeros à esquerda.
QString chaveDaMatricula(const QString &texto);
bool ehTituloDeMatricula(const QString &texto);
// Ordem natural: 2A antes de 10A.
bool menorNatural(const QString &a, const QString &b);

// Lista pronta para importar no PicBinder: RE;NOME;Turma (ou ID;NAME;Class).
QByteArray csvDoPicBinder(const QList<Turma> &turmas);
