
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QKeyEvent>
#include <QPainter>
#include <QMessageBox>
#include <QPointF>
#include <QList>
#include <QRandomGenerator>

// 游戏区域的网格大小
const int GRID_SIZE = 20;
// 每个网格单元的大小
const int CELL_SIZE = 20;
// 游戏初始速度（毫秒）
const int INITIAL_SPEED = 200;

// 方向枚举
enum Direction {
    Up,
    Down,
    Left,
    Right
};

// 蛇的身体段
struct SnakeSegment {
    int x;
    int y;
    SnakeSegment(int x = 0, int y = 0) : x(x), y(y) {}
};

// 自定义游戏区域部件
class GameWidget : public QWidget {
    Q_OBJECT

private:
    QList<SnakeSegment> snake;
    SnakeSegment food;
    Direction direction;
    Direction nextDirection;
    int score;
    bool isGameRunning;
    bool isGamePaused;
    QTimer* gameTimer;

public:
    GameWidget(QWidget* parent = nullptr) : QWidget(parent) {
        // 设置固定大小
        setFixedSize(GRID_SIZE * CELL_SIZE, GRID_SIZE * CELL_SIZE);
        
        // 初始化游戏状态
        initGame();
        
        // 创建游戏定时器
        gameTimer = new QTimer(this);
        connect(gameTimer, &QTimer::timeout, this, &GameWidget::moveSnake);
    }

    // 初始化游戏
    void initGame() {
        // 清空蛇
        snake.clear();
        
        // 初始化蛇的位置（中间）
        int startX = GRID_SIZE / 2;
        int startY = GRID_SIZE / 2;
        
        // 初始蛇有3个段
        snake.append(SnakeSegment(startX, startY));
        snake.append(SnakeSegment(startX - 1, startY));
        snake.append(SnakeSegment(startX - 2, startY));
        
        // 初始方向向右
        direction = Right;
        nextDirection = Right;
        
        // 初始分数为0
        score = 0;
        
        // 生成食物
        generateFood();
        
        // 游戏状态
        isGameRunning = false;
        isGamePaused = false;
        
        // 重绘
        update();
    }

    // 开始游戏
    void startGame() {
        if (!isGameRunning) {
            initGame();
            isGameRunning = true;
            isGamePaused = false;
            gameTimer->start(INITIAL_SPEED);
            emit gameStarted();
        }
    }

    // 暂停/继续游戏
    void togglePause() {
        if (isGameRunning) {
            isGamePaused = !isGamePaused;
            if (isGamePaused) {
                gameTimer->stop();
                emit gamePaused();
            } else {
                gameTimer->start();
                emit gameResumed();
            }
            update();
        }
    }

    // 重新开始游戏
    void restartGame() {
        if (gameTimer->isActive()) {
            gameTimer->stop();
        }
        initGame();
        isGameRunning = true;
        isGamePaused = false;
        gameTimer->start(INITIAL_SPEED);
        emit gameStarted();
    }

    // 生成食物
    void generateFood() {
        bool validPosition = false;
        int x, y;
        
        // 确保食物不会出现在蛇身上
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
        
        food.x = x;
        food.y = y;
    }

    // 移动蛇
    void moveSnake() {
        if (!isGameRunning || isGamePaused) {
            return;
        }
        
        // 更新方向
        direction = nextDirection;
        
        // 计算新的头部位置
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
        
        // 检查碰撞
        if (checkCollision(newHead)) {
            gameOver();
            return;
        }
        
        // 添加新头部
        snake.prepend(newHead);
        
        // 检查是否吃到食物
        if (newHead.x == food.x && newHead.y == food.y) {
            score++;
            emit scoreChanged(score);
            generateFood();
            // 加快游戏速度
            int newSpeed = qMax(50, INITIAL_SPEED - score * 5);
            gameTimer->setInterval(newSpeed);
        } else {
            // 没吃到食物，移除尾部
            snake.removeLast();
        }
        
        // 重绘
        update();
    }

    // 检查碰撞
    bool checkCollision(const SnakeSegment& head) {
        // 撞墙
        if (head.x < 0 || head.x >= GRID_SIZE || 
            head.y < 0 || head.y >= GRID_SIZE) {
            return true;
        }
        
        // 撞自己（不检查第一个段，因为是新添加的头部）
        for (int i = 1; i < snake.size(); ++i) {
            if (head.x == snake[i].x && head.y == snake[i].y) {
                return true;
            }
        }
        
        return false;
    }

    // 游戏结束
    void gameOver() {
        isGameRunning = false;
        gameTimer->stop();
        update();
        emit gameEnded();
    }

    // 设置方向
    void setDirection(Direction newDir) {
        // 不能直接反向
        if ((direction == Up && newDir == Down) ||
            (direction == Down && newDir == Up) ||
            (direction == Left && newDir == Right) ||
            (direction == Right && newDir == Left)) {
            return;
        }
        
        nextDirection = newDir;
    }

    // 获取分数
    int getScore() const {
        return score;
    }

    // 获取游戏运行状态
    bool isRunning() const {
        return isGameRunning;
    }

    // 获取游戏暂停状态
    bool isPaused() const {
        return isGamePaused;
    }

signals:
    void scoreChanged(int newScore);
    void gameStarted();
    void gamePaused();
    void gameResumed();
    void gameEnded();

protected:
    // 绘制游戏
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        
        QPainter painter(this);
        
        // 绘制背景
        painter.fillRect(rect(), QColor(30, 30, 30));
        
        // 绘制网格线
        painter.setPen(QColor(50, 50, 50));
        for (int i = 0; i <= GRID_SIZE; ++i) {
            painter.drawLine(i * CELL_SIZE, 0, i * CELL_SIZE, height());
            painter.drawLine(0, i * CELL_SIZE, width(), i * CELL_SIZE);
        }
        
        // 绘制食物
        painter.setBrush(QColor(255, 80, 80));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(
            food.x * CELL_SIZE + 2, 
            food.y * CELL_SIZE + 2, 
            CELL_SIZE - 4, 
            CELL_SIZE - 4
        );
        
        // 绘制蛇
        for (int i = 0; i < snake.size(); ++i) {
            const SnakeSegment& segment = snake[i];
            
            // 蛇头用不同的颜色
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
        
        // 如果游戏暂停，显示暂停信息
        if (isGamePaused) {
            painter.setPen(QColor(255, 255, 255));
            painter.setFont(QFont("Arial", 24, QFont::Bold));
            painter.drawText(rect(), Qt::AlignCenter, tr("游戏暂停"));
        }
        
        // 如果游戏结束，显示游戏结束信息
        if (!isGameRunning && snake.size() > 0) {
            painter.setPen(QColor(255, 255, 255));
            painter.setFont(QFont("Arial", 24, QFont::Bold));
            painter.drawText(rect(), Qt::AlignCenter, tr("游戏结束"));
        }
        
        // 如果游戏还没开始，显示提示信息
        if (!isGameRunning && snake.size() <= 0) {
            painter.setPen(QColor(255, 255, 255));
            painter.setFont(QFont("Arial", 16));
            painter.drawText(rect(), Qt::AlignCenter, tr("点击开始按钮开始游戏"));
        }
    }
};

// 主窗口类
class MainWindow : public QWidget {
    Q_OBJECT

private:
    GameWidget* gameWidget;
    QLabel* scoreLabel;
    QPushButton* startButton;
    QPushButton* pauseButton;
    QPushButton* restartButton;

public:
    MainWindow(QWidget* parent = nullptr) : QWidget(parent) {
        // 设置窗口标题
        setWindowTitle(tr("贪吃蛇游戏"));
        
        // 设置焦点策略，确保能接收键盘事件
        setFocusPolicy(Qt::StrongFocus);
        
        // 创建布局
        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        
        // 分数标签
        scoreLabel = new QLabel(tr("分数: 0"));
        scoreLabel->setFont(QFont("Arial", 16, QFont::Bold));
        scoreLabel->setAlignment(Qt::AlignCenter);
        scoreLabel->setFocusPolicy(Qt::NoFocus);
        mainLayout->addWidget(scoreLabel);
        
        // 游戏区域
        gameWidget = new GameWidget();
        gameWidget->setFocusPolicy(Qt::StrongFocus);
        mainLayout->addWidget(gameWidget);
        
        // 控制按钮布局
        QHBoxLayout* buttonLayout = new QHBoxLayout();
        
        // 开始按钮
        startButton = new QPushButton(tr("开始游戏"));
        startButton->setFont(QFont("Arial", 12));
        startButton->setFocusPolicy(Qt::NoFocus);
        connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);
        buttonLayout->addWidget(startButton);
        
        // 暂停/继续按钮
        pauseButton = new QPushButton(tr("暂停"));
        pauseButton->setFont(QFont("Arial", 12));
        pauseButton->setEnabled(false);
        pauseButton->setFocusPolicy(Qt::NoFocus);
        connect(pauseButton, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
        buttonLayout->addWidget(pauseButton);
        
        // 重新开始按钮
        restartButton = new QPushButton(tr("重新开始"));
        restartButton->setFont(QFont("Arial", 12));
        restartButton->setEnabled(false);
        restartButton->setFocusPolicy(Qt::NoFocus);
        connect(restartButton, &QPushButton::clicked, this, &MainWindow::onRestartClicked);
        buttonLayout->addWidget(restartButton);
        
        mainLayout->addLayout(buttonLayout);
        
        // 连接游戏信号
        connect(gameWidget, &GameWidget::scoreChanged, this, &MainWindow::updateScore);
        connect(gameWidget, &GameWidget::gameStarted, this, &MainWindow::onGameStarted);
        connect(gameWidget, &GameWidget::gamePaused, this, &MainWindow::onGamePaused);
        connect(gameWidget, &GameWidget::gameResumed, this, &MainWindow::onGameResumed);
        connect(gameWidget, &GameWidget::gameEnded, this, &MainWindow::onGameEnded);
        
        // 设置窗口大小
        adjustSize();
        setFixedSize(size());
    }

protected:
    // 键盘事件处理
    void keyPressEvent(QKeyEvent* event) override {
        // 只有在游戏运行且未暂停时才处理方向键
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
                    // 空格键也可以暂停/继续
                    if (gameWidget->isRunning()) {
                        onPauseClicked();
                    }
                    break;
                default:
                    QWidget::keyPressEvent(event);
                    break;
            }
        } else if (event->key() == Qt::Key_Space && gameWidget->isRunning()) {
            // 暂停状态下，空格键可以继续游戏
            onPauseClicked();
        } else {
            QWidget::keyPressEvent(event);
        }
    }

private slots:
    // 更新分数显示
    void updateScore(int newScore) {
        scoreLabel->setText(tr("分数: %1").arg(newScore));
    }
    
    // 开始按钮点击事件
    void onStartClicked() {
        gameWidget->startGame();
    }
    
    // 暂停/继续按钮点击事件
    void onPauseClicked() {
        gameWidget->togglePause();
    }
    
    // 重新开始按钮点击事件
    void onRestartClicked() {
        gameWidget->restartGame();
    }
    
    // 游戏开始
    void onGameStarted() {
        startButton->setEnabled(false);
        pauseButton->setEnabled(true);
        pauseButton->setText(tr("暂停"));
        restartButton->setEnabled(true);
    }
    
    // 游戏暂停
    void onGamePaused() {
        pauseButton->setText(tr("继续"));
    }
    
    // 游戏继续
    void onGameResumed() {
        pauseButton->setText(tr("暂停"));
    }
    
    // 游戏结束
    void onGameEnded() {
        startButton->setEnabled(true);
        startButton->setText(tr("开始游戏"));
        pauseButton->setEnabled(false);
        restartButton->setEnabled(true);
        
        // 显示游戏结束提示框
        QMessageBox msgBox;
        msgBox.setWindowTitle(tr("游戏结束"));
        msgBox.setText(tr("游戏结束！\n\n最终分数: %1").arg(gameWidget->getScore()));
        msgBox.setInformativeText(tr("点击开始游戏或重新开始按钮可以再次游戏。"));
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
    }
};

// 主函数
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // 设置应用程序样式
    app.setStyle("Fusion");
    
    // 创建主窗口
    MainWindow mainWindow;
    mainWindow.show();
    
    return app.exec();
}

#include "snake_game.moc"
