#include "mainwindow.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {

    setWindowTitle("迷宫游戏");
    setMinimumSize(520, 600);
    setStyleSheet("background-color: #1a1a2e;");

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(20);

    // 标题
    titleLabel = new QLabel("迷宫游戏");
    titleLabel->setStyleSheet("color: #eee; font-size: 28px; font-weight: bold;");
    titleLabel->setAlignment(Qt::newItemAlign);

    // 步数标签
    stepLabel = new QLabel("步数: 0");
    stepLabel->setStyleSheet("color: #aaa; font-size: 18px;");

    // 迷宫widget
    mazeWidget = new Maze(15, 15);

    // 按钮
    newGameBtn = new QPushButton("新游戏");
    newGameBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #4a4a6a;"
        "   color: white;"
        "   border: none;"
        "   padding: 10px 30px;"
        "   font-size: 16px;"
        "   border-radius: 5px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #5a5a8a;"
        "}"
    );

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(stepLabel);
    mainLayout->addWidget(mazeWidget);
    mainLayout->addWidget(newGameBtn);

    connect(newGameBtn, &QPushButton::clicked, this, &MainWindow::onNewGame);
    connect(mazeWidget, &Maze::stepCountChanged, this, &MainWindow::onStepChanged);
    connect(mazeWidget, &Maze::gameWon, this, &MainWindow::onGameWon);
}

MainWindow::~MainWindow() {
}

void MainWindow::onNewGame() {
    mazeWidget->resetGame();
}

void MainWindow::onStepChanged(int steps) {
    stepLabel->setText(QString("步数: %1").arg(steps));
}

void MainWindow::onGameWon() {
    QMessageBox::information(this, "恭喜", "你走出迷宫了！");
}
