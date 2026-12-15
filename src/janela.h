#pragma once
#include "carometro.h"
#include "fotos.h"
#include "lista.h"
#include <QMainWindow>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTabWidget;
class QTreeWidget;

class Previa;

class Janela : public QMainWindow {
    Q_OBJECT
public:
    Janela();
    void abrirLista(const QString &arquivo);
    void abrirFotos(const QString &pasta);
    void definirSaida(const QString &pasta);
    void mostrarAba(int n);

    // Recria a janela no outro idioma, com a mesma lista e as mesmas pastas.
    void continuarDe(const Janela &outra);

signals:
    void idiomaTrocado();

protected:
    void dragEnterEvent(QDragEnterEvent *e) override;
    void dropEvent(QDropEvent *e) override;

private:
    void preencherColunas();
    void remontar();
    void religar();
    void atualizarTurmas();
    void atualizarPrevia();
    void atualizarBotoes();
    void gerar();
    void salvarListaDoCelular();
    void salvarSemFoto();
    void criarMenu();
    void ajuda();
    void sobre();
    void licenca();
    Opcoes opcoes() const;
    QList<int> marcadas() const;
    QString pastaDeSaida() const;

    QString m_arquivo, m_pastaFotos;
    QList<Folha> m_folhas;
    ListaLida m_lista;
    Fotos m_fotos;
    int m_turmaAtual = 0, m_pagina = 0;
    bool m_enchendo = false;

    QLineEdit *m_campoLista, *m_campoFotos, *m_campoSaida, *m_titulo;
    QComboBox *m_colMatricula, *m_colNome, *m_colTurma, *m_ordem;
    QCheckBox *m_mostrarSemFoto;
    QLabel *m_resumoLista, *m_resumoFotos, *m_textoPagina;
    QTreeWidget *m_turmas, *m_semFoto;
    QPushButton *m_gerar, *m_anterior, *m_proxima, *m_listaCelular, *m_salvarSemFoto;
    QTabWidget *m_abas;
    Previa *m_previa;
};
