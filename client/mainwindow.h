#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QTcpSocket>
#include "gameboard.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartClicked();
    void onScoreChanged(int score);
    void onGameOver(int finalScore);
    void onSocketConnected();
    void onSocketReadyRead();
    void onSocketError();

private:
    void setupUi();

    GameBoard *m_board;
    QLabel *m_scoreLabel;
    QLineEdit *m_nameEdit;
    QPushButton *m_startBtn;
    QTextEdit *m_leaderBoard;
    QLabel *m_quoteLabel;
    QTcpSocket *m_socket;
};

#endif
