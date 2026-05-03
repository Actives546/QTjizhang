#include "main_window.h"

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle(tr("贪吃蛇游戏"));
    setFocusPolicy(Qt::StrongFocus);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QHBoxLayout* scoreLayout = new QHBoxLayout();
    
    scoreLabel = new QLabel(tr("分数: 0"));
    scoreLabel->setFont(QFont("Arial", 16, QFont::Bold));
    scoreLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    scoreLabel->setFocusPolicy(Qt::NoFocus);
    scoreLayout->addWidget(scoreLabel);
    
    scoreLayout->addStretch();
    
    highScoreLabel = new QLabel(tr("最高分: 0"));
    highScoreLabel->setFont(QFont("Arial", 16, QFont::Bold));
    highScoreLabel->setStyleSheet("color: #FFD700;");
    highScoreLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    highScoreLabel->setFocusPolicy(Qt::NoFocus);
    scoreLayout->addWidget(highScoreLabel);
    
    mainLayout->addLayout(scoreLayout);

    gameWidget = new GameWidget();
    gameWidget->setFocusPolicy(Qt::StrongFocus);
    mainLayout->addWidget(gameWidget);

    loadHighScore();

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    startButton = new QPushButton(tr("开始游戏"));
    startButton->setFont(QFont("Arial", 12));
    startButton->setFocusPolicy(Qt::NoFocus);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    buttonLayout->addWidget(startButton);

    pauseButton = new QPushButton(tr("暂停"));
    pauseButton->setFont(QFont("Arial", 12));
    pauseButton->setEnabled(false);
    pauseButton->setFocusPolicy(Qt::NoFocus);
    connect(pauseButton, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
    buttonLayout->addWidget(pauseButton);

    restartButton = new QPushButton(tr("重新开始"));
    restartButton->setFont(QFont("Arial", 12));
    restartButton->setEnabled(false);
    restartButton->setFocusPolicy(Qt::NoFocus);
    connect(restartButton, &QPushButton::clicked, this, &MainWindow::onRestartClicked);
    buttonLayout->addWidget(restartButton);

    mainLayout->addLayout(buttonLayout);

    connect(gameWidget, &GameWidget::scoreChanged, this, &MainWindow::updateScore);
    connect(gameWidget, &GameWidget::highScoreChanged, this, &MainWindow::updateHighScore);
    connect(gameWidget, &GameWidget::gameStarted, this, &MainWindow::onGameStarted);
    connect(gameWidget, &GameWidget::gamePaused, this, &MainWindow::onGamePaused);
    connect(gameWidget, &GameWidget::gameResumed, this, &MainWindow::onGameResumed);
    connect(gameWidget, &GameWidget::gameEnded, this, &MainWindow::onGameEnded);

    adjustSize();
    setFixedSize(size());
}

void MainWindow::loadHighScore() {
    QSettings settings("MyCompany", "SnakeGame");
    int savedHighScore = settings.value("highScore", 0).toInt();
    highScoreLabel->setText(tr("最高分: %1").arg(savedHighScore));
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (gameWidget->isRunning() && !gameWidget->isPaused()) {
        switch (event->key()) {
            case Qt::Key_Up:
                gameWidget->setDirection(Up);
                break;
            case Qt::Key_Down:
                gameWidget->setDirection(Down);
                break;
            case Qt::Key_Left:
                gameWidget->setDirection(Left);
                break;
            case Qt::Key_Right:
                gameWidget->setDirection(Right);
                break;
            case Qt::Key_Space:
                if (gameWidget->isRunning()) {
                    onPauseClicked();
                }
                break;
            default:
                QWidget::keyPressEvent(event);
                break;
        }
    } else if (event->key() == Qt::Key_Space && gameWidget->isRunning()) {
        onPauseClicked();
    } else {
        QWidget::keyPressEvent(event);
    }
}

void MainWindow::updateScore(int newScore) {
    scoreLabel->setText(tr("分数: %1").arg(newScore));
}

void MainWindow::updateHighScore(int newHighScore) {
    highScoreLabel->setText(tr("最高分: %1").arg(newHighScore));
}

void MainWindow::onStartClicked() {
    DifficultyDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Difficulty selected = dialog.getSelectedDifficulty();
        gameWidget->startGame(selected);
    }
}

void MainWindow::onPauseClicked() {
    gameWidget->togglePause();
}

void MainWindow::onRestartClicked() {
    DifficultyDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Difficulty selected = dialog.getSelectedDifficulty();
        gameWidget->startGame(selected);
    }
}

void MainWindow::onGameStarted() {
    startButton->setEnabled(false);
    pauseButton->setEnabled(true);
    pauseButton->setText(tr("暂停"));
    restartButton->setEnabled(true);
    updateScore(0);
}

void MainWindow::onGamePaused() {
    pauseButton->setText(tr("继续"));
}

void MainWindow::onGameResumed() {
    pauseButton->setText(tr("暂停"));
}

void MainWindow::onGameEnded(int finalScore, bool newRecord) {
    startButton->setEnabled(true);
    startButton->setText(tr("开始游戏"));
    pauseButton->setEnabled(false);
    restartButton->setEnabled(true);

    QMessageBox msgBox;
    msgBox.setWindowTitle(tr("游戏结束"));
    
    QString message;
    if (newRecord) {
        message = tr("游戏结束！\n\n最终分数: %1\n\n🎉 新纪录！").arg(finalScore);
        msgBox.setIcon(QMessageBox::Information);
    } else {
        message = tr("游戏结束！\n\n最终分数: %1\n\n最高分: %2").arg(finalScore).arg(gameWidget->getHighScore());
        msgBox.setIcon(QMessageBox::Information);
    }
    
    msgBox.setText(message);
    msgBox.setInformativeText(tr("点击开始游戏按钮可以再次游戏。"));
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}
