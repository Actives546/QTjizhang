#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QMessageBox>
#include <QSettings>

#include "game_widget.h"
#include "difficulty_dialog.h"
#include "snake_types.h"

class MainWindow : public QWidget {
    Q_OBJECT

private:
    GameWidget* gameWidget;
    QLabel* scoreLabel;
    QLabel* highScoreLabel;
    QPushButton* startButton;
    QPushButton* pauseButton;
    QPushButton* restartButton;

public:
    MainWindow(QWidget* parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void updateScore(int newScore);
    void updateHighScore(int newHighScore);
    void onStartClicked();
    void onPauseClicked();
    void onRestartClicked();
    void onGameStarted();
    void onGamePaused();
    void onGameResumed();
    void onGameEnded(int finalScore, bool newRecord);

private:
    void loadHighScore();
};

#endif
