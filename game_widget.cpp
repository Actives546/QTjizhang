#include <cmath>
#include "game_widget.h"
#include <QSettings>
#include <QMessageBox>
#include <QPolygonF>
#include <QPointF>
#include <QPainterPath>
#include <QGradient>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const int INITIAL_SPEED_EASY = 300;
const int INITIAL_SPEED_MEDIUM = 200;
const int INITIAL_SPEED_HARD = 100;
const int MIN_SPEED = 50;

const int GOLDEN_FOOD_DURATION = 5000;
const int PURPLE_FOOD_DURATION = 8000;
const int RAINBOW_FOOD_DURATION = 3000;
const int ORANGE_FOOD_DURATION = 6000;
const int PINK_FOOD_DURATION = 7000;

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

int GameWidget::getFoodPoints(FoodType type) {
    switch (type) {
        case NormalFood: return 1;
        case GoldenFood: return 3;
        case BlueFood: return 2;
        case PurpleFood: return 4;
        case GreenFood: return -1;
        case RainbowFood: return 5;
        case OrangeFood: return 2;
        case CyanFood: return 1;
        case PinkFood: return 3;
        default: return 1;
    }
}

int GameWidget::getFoodDuration(FoodType type) {
    switch (type) {
        case GoldenFood: return GOLDEN_FOOD_DURATION;
        case PurpleFood: return PURPLE_FOOD_DURATION;
        case RainbowFood: return RAINBOW_FOOD_DURATION;
        case OrangeFood: return ORANGE_FOOD_DURATION;
        case PinkFood: return PINK_FOOD_DURATION;
        default: return 0;
    }
}

bool GameWidget::isFoodTemporary(FoodType type) {
    return type == GoldenFood || type == PurpleFood || 
           type == RainbowFood || type == OrangeFood || 
           type == PinkFood;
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
            if (isFoodTemporary(currentFood.type)) {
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
    
    if (random < 45) {
        generateNormalFood();
    } else if (random < 60) {
        generateGoldenFood();
    } else if (random < 72) {
        generateBlueFood();
    } else if (random < 82) {
        generatePurpleFood();
    } else if (random < 88) {
        generateGreenFood();
    } else if (random < 92) {
        generateRainbowFood();
    } else if (random < 96) {
        generateOrangeFood();
    } else if (random < 98) {
        generateCyanFood();
    } else {
        generatePinkFood();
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

void GameWidget::generateBlueFood() {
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

    currentFood = Food(x, y, BlueFood);
}

void GameWidget::generatePurpleFood() {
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

    currentFood = Food(x, y, PurpleFood);
    foodTimer->start(PURPLE_FOOD_DURATION);
}

void GameWidget::generateGreenFood() {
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

    currentFood = Food(x, y, GreenFood);
}

void GameWidget::generateRainbowFood() {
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

    currentFood = Food(x, y, RainbowFood);
    foodTimer->start(RAINBOW_FOOD_DURATION);
}

void GameWidget::generateOrangeFood() {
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

    currentFood = Food(x, y, OrangeFood);
    foodTimer->start(ORANGE_FOOD_DURATION);
}

void GameWidget::generateCyanFood() {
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

    currentFood = Food(x, y, CyanFood);
}

void GameWidget::generatePinkFood() {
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

    currentFood = Food(x, y, PinkFood);
    foodTimer->start(PINK_FOOD_DURATION);
}

void GameWidget::onFoodTimeout() {
    if (isFoodTemporary(currentFood.type) && isGameRunning && !isGamePaused) {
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
        int points = getFoodPoints(currentFood.type);
        score += points;
        if (score < 0) score = 0;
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

    drawFood(painter, currentFood);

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

void GameWidget::drawFood(QPainter& painter, const Food& food) {
    int x = food.x * CELL_SIZE;
    int y = food.y * CELL_SIZE;

    switch (food.type) {
        case NormalFood:
            drawNormalFood(painter, x, y);
            break;
        case GoldenFood:
            drawGoldenFood(painter, x, y);
            break;
        case BlueFood:
            drawBlueFood(painter, x, y);
            break;
        case PurpleFood:
            drawPurpleFood(painter, x, y);
            break;
        case GreenFood:
            drawGreenFood(painter, x, y);
            break;
        case RainbowFood:
            drawRainbowFood(painter, x, y);
            break;
        case OrangeFood:
            drawOrangeFood(painter, x, y);
            break;
        case CyanFood:
            drawCyanFood(painter, x, y);
            break;
        case PinkFood:
            drawPinkFood(painter, x, y);
            break;
    }
}

void GameWidget::drawNormalFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(255, 80, 80));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(x + 2, y + 2, CELL_SIZE - 4, CELL_SIZE - 4);
}

void GameWidget::drawGoldenFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(255, 215, 0));
    painter.setPen(QColor(255, 165, 0));
    
    int cx = x + CELL_SIZE / 2;
    int cy = y + CELL_SIZE / 2;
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

void GameWidget::drawBlueFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(65, 105, 225));
    painter.setPen(QColor(30, 60, 180));
    painter.drawRect(x + 3, y + 3, CELL_SIZE - 6, CELL_SIZE - 6);
}

void GameWidget::drawPurpleFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(148, 0, 211));
    painter.setPen(QColor(100, 0, 160));
    
    int cx = x + CELL_SIZE / 2;
    int cy = y + CELL_SIZE / 2;
    int r = CELL_SIZE / 2 - 2;

    QPolygonF diamond;
    diamond.append(QPointF(cx, cy - r));
    diamond.append(QPointF(cx + r, cy));
    diamond.append(QPointF(cx, cy + r));
    diamond.append(QPointF(cx - r, cy));

    painter.drawPolygon(diamond);
}

void GameWidget::drawGreenFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(34, 139, 34));
    painter.setPen(QColor(0, 100, 0));
    
    int cx = x + CELL_SIZE / 2;
    int cy = y + CELL_SIZE / 2;
    int r = CELL_SIZE / 2 - 2;

    QPolygonF triangle;
    triangle.append(QPointF(cx, cy - r));
    triangle.append(QPointF(cx + r, cy + r));
    triangle.append(QPointF(cx - r, cy + r));

    painter.drawPolygon(triangle);
}

void GameWidget::drawRainbowFood(QPainter& painter, int x, int y) {
    int cx = x + CELL_SIZE / 2;
    int cy = y + CELL_SIZE / 2;
    int r = CELL_SIZE / 2 - 2;

    QConicalGradient gradient(cx, cy, 0);
    gradient.setColorAt(0.0, Qt::red);
    gradient.setColorAt(0.17, Qt::yellow);
    gradient.setColorAt(0.33, Qt::green);
    gradient.setColorAt(0.5, Qt::cyan);
    gradient.setColorAt(0.67, Qt::blue);
    gradient.setColorAt(0.83, QColor(148, 0, 211));
    gradient.setColorAt(1.0, Qt::red);

    painter.setBrush(gradient);
    painter.setPen(QColor(255, 255, 255));

    QPolygonF hexagon;
    for (int i = 0; i < 6; ++i) {
        double angle = (i * 60 - 30) * M_PI / 180.0;
        hexagon.append(QPointF(cx + r * cos(angle), cy + r * sin(angle)));
    }

    painter.drawPolygon(hexagon);
}

void GameWidget::drawOrangeFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(255, 140, 0));
    painter.setPen(QColor(200, 100, 0));
    
    int cx = x + CELL_SIZE / 2;
    int cy = y + CELL_SIZE / 2;
    int r = CELL_SIZE / 2 - 2;

    QPolygonF octagon;
    for (int i = 0; i < 8; ++i) {
        double angle = (i * 45 - 22.5) * M_PI / 180.0;
        octagon.append(QPointF(cx + r * cos(angle), cy + r * sin(angle)));
    }

    painter.drawPolygon(octagon);
}

void GameWidget::drawCyanFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(0, 197, 205));
    painter.setPen(QColor(0, 150, 160));
    
    int rx = (CELL_SIZE - 4) / 2;
    int ry = (CELL_SIZE - 8) / 2;
    
    painter.drawEllipse(x + 2, y + 4, rx * 2, ry * 2);
}

void GameWidget::drawPinkFood(QPainter& painter, int x, int y) {
    painter.setBrush(QColor(255, 105, 180));
    painter.setPen(QColor(220, 80, 150));
    
    int cx = x + CELL_SIZE / 2;
    int cy = y + CELL_SIZE / 2;
    int r = CELL_SIZE / 2 - 3;

    QPolygonF heart;
    heart.append(QPointF(cx, cy + r * 0.8));
    
    QPainterPath path;
    path.moveTo(cx, cy + r * 0.8);
    path.cubicTo(cx - r * 1.2, cy - r * 0.2, cx - r * 0.6, cy - r * 1.0, cx, cy - r * 0.4);
    path.cubicTo(cx + r * 0.6, cy - r * 1.0, cx + r * 1.2, cy - r * 0.2, cx, cy + r * 0.8);
    
    painter.drawPath(path);
}
