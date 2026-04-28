#pragma once

#include <vector>
#include <stack>
#include <random>
#include <raylib.h>

struct Cell {
    bool visited = false;
    bool wall[4] = {true, true, true, true}; // 上右下左
};

enum Direction { UP, RIGHT, DOWN, LEFT };

class Maze {
public:
    Maze(int rows = 15, int cols = 15);
    void Generate();
    void Reset();
    void MovePlayer(Direction dir);
    void Draw() const;
    bool CheckWin() const;
    int GetStepCount() const { return stepCount; }

private:
    int rows, cols;
    int cellSize;
    int playerRow, playerCol;
    int endRow, endCol;
    int stepCount;
    std::vector<std::vector<Cell>> grid;
    std::mt19937 rng;

    void InitGrid();
    void RemoveWall(int r1, int c1, int r2, int c2, Direction dir);
    Direction GetOpposite(Direction dir);
    void GenerateDFS();
    bool CanMove(Direction dir) const;
};
