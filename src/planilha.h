#pragma once
#include <QList>
#include <QString>
#include <QStringList>

struct Folha {
    QString nome;
    QList<QStringList> linhas;
};

// Lê .xlsx/.xlsm (Excel), .ods (LibreOffice Calc) e .csv/.txt/.tsv.
// Em caso de erro devolve vazio e explica em `erro`.
QList<Folha> lerPlanilha(const QString &caminho, QString *erro);

// Separa um texto em linhas e colunas (; , ou tabulação; aceita aspas).
QList<QStringList> lerCsv(const QByteArray &dados);
