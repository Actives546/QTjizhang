#include "game_widget.h"
#include <QSettings>
#include <QMessageBox>

const int INITIAL_SPEED_EASY = 300;
const int INITIAL_SPEED_MEDIUM = 200;
const int INITIAL_SPEED_HARD = 100;
const int MIN_SPEED = 50;
const int GOLDEN_FOOD_DURATION = 5000;

GameWidget::GameWidget(QWidget* parent) : QWidget(parent) {
    setFixedSize(GRID_SIZE * CELL_SIZE, GRID_SIZE * CELL_SIZE);
    setFocusPolicy(Qt::StrongFocus);

    highScore = 0;
    loadHighScore();

    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &GameWidget::moveSnake);

    foodTimer = new QTimer(this);
    foodTimer->setSingleShot(true);
    connect(foodTimer, &QTimer::timeout, this, &GameWidget::onFoodTimeout);

    initGame();
}

GameWidget::~GameWidget() {
    saveHighScore();
}

void GameWidget::loadHighScore() {
    QSettings settings("MyCompany", "SnakeGame");
    highScore = settings.value("highScore", 0).toInt();
}

void GameWidget::saveHighScore() {
    QSettings settings("MyCompany", "SnakeGame");
    settings.setValue("highScore", highScore);
}

void GameWidget::initGame() {
    snake.clear();

    int startX = GRID_SIZE / 2;
    int startY = GRID_SIZE / 2;

    for (int i = 0; i < initialSnakeLength; ++i) {
        snake.append(SnakeSegment(startX - i, startY));
    }

    direction = Right;
    nextDirection = Right;
    score = 0;

    generateFood();

    isGameRunning = false;
    isGamePaused = false;

    update();
}

void GameWidget::startGame(Difficulty diff) {
    if (!isGameRunning) {
        difficulty = diff;

        switch (difficulty) {
            case Easy:
                baseSpeed = INITIAL_SPEED_EASY;
                initialSnakeLength = 2;
                break;
            case Medium:
            default:
                baseSpeed = INITIAL_SPEED_MEDIUM;
                initialSnakeLength = 3;
                break;
            case Hard:
                baseSpeed = INITIAL_SPEED_HARD;
                initialSnakeLength = 5;
                break;
        }

        initGame();
        isGameRunning = true;
        isGamePaused = false;
        gameTimer->start(baseSpeed);
        emit gameStarted();
    }
}

void GameWidget::togglePause() {
    if (isGameRunning) {
        isGamePaused = !isGamePaused;
        if (isGamePaused) {
            gameTimer->stop();
            if (foodTimer->isActive()) {
                foodTimer->stop();
            }
            emit gamePaused();
        } else {
            gameTimer->start();
            if (currentFood.type == GoldenFood) {
                foodTimer->start();
            }
            emit gameResumed();
        }
        update();
    }
}

void GameWidget::restartGame() {
    if (gameTimer->isActive()) {
        gameTimer->stop();
    }
    if (foodTimer->isActive()) {
        foodTimer->stop();
    }
    initGame();
    isGameRunning = true;
    isGamePaused = false;
    gameTimer->start(baseSpeed);
    emit gameStarted();
}

void GameWidget::generateFood() {
    if (foodTimer->isActive()) {
        foodTimer->stop();
    }

    int random = QRandomGenerator::global()->bounded(100);
    if (random < 20) {
        generateGoldenFood();
    } else {
        generateNormalFood();
    }
}

void GameWidget::generateNormalFood() {
    bool validPosition = false;
    int x, y;

    while (!validPosition) {
        x = QRandomGenerator::global()->bounded(GRID_SIZE);
        y = QRandomGenerator::global()->bounded(GRID_SIZE);

        validPosition = true;
        for (const SnakeSegment& segment : snake) {
            if (segment.x == x && segment.y == y) {
                validPosition = false;
                break;
            }
        }
    }

    currentFood = Food(x, y, NormalFood);
}

void GameWidget::generateGoldenFood() {
    bool validPosition = false;
    int x, y;

    while (!validPosition) {
        x = QRandomGenerator::global()->bounded(GRID_SIZE);
        y = QRandomGenerator::global()->bounded(GRID_SIZE);

        validPosition = true;
        for (const SnakeSegment& segment : snake) {
            if (segment.x == x && segment.y == y) {
                validPosition = false;
                break;
            }
        }
    }

    currentFood = Food(x, y, GoldenFood);
    foodTimer->start(GOLDEN_FOOD_DURATION);
}

void GameWidget::onFoodTimeout() {
    if (currentFood.type == GoldenFood && isGameRunning && !isGamePaused) {
        generateNormalFood();
        update();
    }
}

void GameWidget::moveSnake() {
    if (!isGameRunning || isGamePaused) {
        return;
    }

    direction = nextDirection;

    SnakeSegment newHead = snake.first();

    switch (direction) {
        case Up:
            newHead.y--;
            break;
        case Down:
            newHead.y++;
            break;
        case Left:
            newHead.x--;
            break;
        case Right:
            newHead.x++;
            break;
    }

    if (checkCollision(newHead)) {
        gameOver();
        return;
    }

    snake.prepend(newHead);

    if (newHead.x == currentFood.x && newHead.y == currentFood.y) {
        int points = (currentFood.type == NormalFood) ? 1 : 3;
        score += points;
        emit scoreChanged(score);

        if (foodTimer->isActive()) {
            foodTimer->stop();
        }

        generateFood();
        updateSpeed();
    } else {
        snake.removeLast();
    }

    update();
}

void GameWidget::updateSpeed() {
    int speedReduction = score * 2;
    int newSpeed = qMax(MIN_SPEED, baseSpeed - speedReduction);
    gameTimer->setInterval(newSpeed);
}

bool GameWidget::checkCollision(const SnakeSegment& head) {
    if (head.x < 0 || head.x >= GRID_SIZE || 
        head.y < 0 || head.y >= GRID_SIZE) {
        return true;
    }

    for (int i = 1; i < snake.size(); ++i) {
        if (head.x == snake[i].x && head.y == snake[i].y) {
            return true;
        }
    }

    return false;
}

void GameWidget::gameOver() {
    isGameRunning = false;
    gameTimer->stop();
    
    if (foodTimer->isActive()) {
        foodTimer->stop();
    }

    bool newRecord = false;
    if (score > highScore) {
        highScore = score;
        saveHighScore();
        emit highScoreChanged(highScore);
        newRecord = true;
    }

    update();
    emit gameEnded(score, newRecord);
}

void GameWidget::setDirection(Direction newDir) {
    if ((direction == Up && newDir == Down) ||
        (direction == Down && newDir == Up) ||
        (direction == Left && newDir == Right) ||
        (direction == Right && newDir == Left)) {
        return;
    }

    nextDirection = newDir;
}

int GameWidget::getScore() const {
    return score;
}

int GameWidget::getHighScore() const {
    return highScore;
}

bool GameWidget::isRunning() const {
    return isGameRunning;
}

bool GameWidget::isPaused() const {
    return isGamePaused;
}

Difficulty GameWidget::getDifficulty() const {
    return difficulty;
}

void GameWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);

    painter.fillRect(rect(), QColor(30, 30, 30));

    painter.setPen(QColor(50, 50, 50));
    for (int i = 0; i <= GRID_SIZE; ++i) {
        painter.drawLine(i * CELL_SIZE, 0, i * CELL_SIZE, height());
        painter.drawLine(0, i * CELL_SIZE, width(), i * CELL_SIZE);
    }

    if (currentFood.type == NormalFood) {
        painter.setBrush(QColor(255, 80, 80));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(
            currentFood.x * CELL_SIZE + 2, 
            currentFood.y * CELL_SIZE + 2, 
            CELL_SIZE - 4, 
            CELL_SIZE - 4
        );
    } else {
        painter.setBrush(QColor(255, 215, 0));
        painter.setPen(QColor(255, 165, 0));
        int cx = currentFood.x * CELL_SIZE + CELL_SIZE / 2;
        int cy = currentFood.y * CELL_SIZE + CELL_SIZE / 2;
        int r = CELL_SIZE / 2 - 2;

        QPolygonF star;
        for (int i = 0; i < 5; ++i) {
            double angle = (i * 72 - 90) * M_PI / 180.0;
            star.append(QPointF(cx + r * cos(angle), cy + r * sin(angle)));
            
            double innerAngle = ((i * 72) + 36 - 90) * M_PI / 180.0;
            star.append(QPointF(cx + r * 0.5 * cos(innerAngle), cy + r * 0.5 * sin(innerAngle)));
        }

        painter.drawPolygon(star);
    }

    for (int i = 0; i < snake.size(); ++i) {
        const SnakeSegment& segment = snake[i];

        if (i == 0) {
            painter.setBrush(QColor(0, 200, 0));
        } else {
            painter.setBrush(QColor(0, 255, 0));
        }

        painter.setPen(Qt::NoPen);
        painter.drawRect(
            segment.x * CELL_SIZE + 1, 
            segment.y * CELL_SIZE + 1, 
            CELL_SIZE - 2, 
            CELL_SIZE - 2
        );
    }

    if (isGamePaused) {
        painter.setPen(QColor(255, 255, 255));
        painter.setFont(QFont("Arial", 24, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, tr("游戏暂停"));
    }

    if (!isGameRunning && snake.size() > 0) {
        painter.setPen(QColor(255, 255, 255));
        painter.setFont(QFont("Arial", 24, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, tr("游戏结束"));
    }

    if (!isGameRunning && snake.size() <= 0) {
        painter.setPen(QColor(255, 255, 255));
        painter.setFont(QFont("Arial", 16));
        painter.drawText(rect(), Qt::AlignCenter, tr("点击开始按钮选择难度"));
    }
}
