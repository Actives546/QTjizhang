#ifndef SNAKE_TYPES_H
#define SNAKE_TYPES_H

const int GRID_SIZE = 20;
const int CELL_SIZE = 20;

enum Direction {
    Up,
    Down,
    Left,
    Right
};

enum Difficulty {
    Easy,
    Medium,
    Hard
};

enum FoodType {
    NormalFood,
    GoldenFood,
    BlueFood,
    PurpleFood,
    GreenFood,
    RainbowFood,
    OrangeFood,
    CyanFood,
    PinkFood
};

struct SnakeSegment {
    int x;
    int y;
    SnakeSegment(int x = 0, int y = 0) : x(x), y(y) {}
};

struct Food {
    int x;
    int y;
    FoodType type;
    Food(int x = 0, int y = 0, FoodType type = NormalFood) : x(x), y(y), type(type) {}
};

#endif
