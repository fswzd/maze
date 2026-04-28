#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include "maze.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNewGame();
    void onStepChanged(int steps);
    void onGameWon();

private:
    Maze *mazeWidget;
    QLabel *stepLabel;
    QLabel *titleLabel;
    QPushButton *newGameBtn;
};

#endif // MAINWINDOW_H
