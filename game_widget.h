#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QWidget>
#include <QTimer>
#include <QPainter>
#include <QKeyEvent>
#include <QList>
#include <QRandomGenerator>

#include "snake_types.h"

class GameWidget : public QWidget {
    Q_OBJECT

private:
    QList<SnakeSegment> snake;
    Food currentFood;
    Direction direction;
    Direction nextDirection;
    int score;
    int highScore;
    bool isGameRunning;
    bool isGamePaused;
    QTimer* gameTimer;
    QTimer* foodTimer;
    Difficulty difficulty;
    int baseSpeed;
    int initialSnakeLength;

public:
    GameWidget(QWidget* parent = nullptr);
    ~GameWidget();

    void initGame();
    void startGame(Difficulty diff = Medium);
    void togglePause();
    void restartGame();
    void setDirection(Direction newDir);

    int getScore() const;
    int getHighScore() const;
    bool isRunning() const;
    bool isPaused() const;
    Difficulty getDifficulty() const;

signals:
    void scoreChanged(int newScore);
    void highScoreChanged(int newHighScore);
    void gameStarted();
    void gamePaused();
    void gameResumed();
    void gameEnded(int finalScore, bool newRecord);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void generateFood();
    void generateNormalFood();
    void generateGoldenFood();
    void moveSnake();
    bool checkCollision(const SnakeSegment& head);
    void gameOver();
    void updateSpeed();
    void onFoodTimeout();
    void loadHighScore();
    void saveHighScore();
};

#endif
