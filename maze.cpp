#include "maze.h"

Maze::Maze(int rows, int cols) : rows(rows), cols(cols), cellSize(40), stepCount(0), rng(std::random_device{}()) {
    playerRow = 0;
    playerCol = 0;
    endRow = rows - 1;
    endCol = cols - 1;
    InitGrid();
    Generate();
}

void Maze::InitGrid() {
    grid.resize(rows);
    for (int i = 0; i < rows; ++i) {
        grid[i].resize(cols);
        for (int j = 0; j < cols; ++j) {
            grid[i][j].visited = false;
            grid[i][j].wall[UP] = true;
            grid[i][j].wall[RIGHT] = true;
            grid[i][j].wall[DOWN] = true;
            grid[i][j].wall[LEFT] = true;
        }
    }
}

void Maze::Generate() {
    GenerateDFS();
}

void Maze::GenerateDFS() {
    std::stack<std::pair<int, int>> stack;
    int startR = 0, startC = 0;
    grid[startR][startC].visited = true;
    stack.push({startR, startC});

    while (!stack.empty()) {
        auto [r, c] = stack.top();
        stack.pop();

        std::vector<Direction> neighbors;
        std::vector<std::pair<int, int>> neighborCells;

        if (r > 0 && !grid[r-1][c].visited) {
            neighbors.push_back(UP);
            neighborCells.push_back({r-1, c});
        }
        if (c < cols-1 && !grid[r][c+1].visited) {
            neighbors.push_back(RIGHT);
            neighborCells.push_back({r, c+1});
        }
        if (r < rows-1 && !grid[r+1][c].visited) {
            neighbors.push_back(DOWN);
            neighborCells.push_back({r+1, c});
        }
        if (c > 0 && !grid[r][c-1].visited) {
            neighbors.push_back(LEFT);
            neighborCells.push_back({r, c-1});
        }

        if (!neighbors.empty()) {
            stack.push({r, c});

            int idx = rng() % neighbors.size();
            Direction dir = neighbors[idx];
            int nr = neighborCells[idx].first;
            int nc = neighborCells[idx].second;

            RemoveWall(r, c, nr, nc, dir);
            grid[nr][nc].visited = true;
            stack.push({nr, nc});
        }
    }
}

void Maze::RemoveWall(int r1, int c1, int r2, int c2, Direction dir) {
    if (dir == UP) {
        grid[r1][c1].wall[UP] = false;
        grid[r2][c2].wall[DOWN] = false;
    } else if (dir == RIGHT) {
        grid[r1][c1].wall[RIGHT] = false;
        grid[r2][c2].wall[LEFT] = false;
    } else if (dir == DOWN) {
        grid[r1][c1].wall[DOWN] = false;
        grid[r2][c2].wall[UP] = false;
    } else if (dir == LEFT) {
        grid[r1][c1].wall[LEFT] = false;
        grid[r2][c2].wall[RIGHT] = false;
    }
}

Direction Maze::GetOpposite(Direction dir) {
    switch(dir) {
        case UP: return DOWN;
        case DOWN: return UP;
        case LEFT: return RIGHT;
        case RIGHT: return LEFT;
    }
    return UP;
}

bool Maze::CanMove(Direction dir) const {
    if (grid[playerRow][playerCol].wall[dir]) return false;

    if (dir == UP && playerRow <= 0) return false;
    if (dir == DOWN && playerRow >= rows - 1) return false;
    if (dir == LEFT && playerCol <= 0) return false;
    if (dir == RIGHT && playerCol >= cols - 1) return false;

    return true;
}

void Maze::MovePlayer(Direction dir) {
    if (!CanMove(dir)) return;

    if (dir == UP) playerRow--;
    else if (dir == DOWN) playerRow++;
    else if (dir == LEFT) playerCol--;
    else if (dir == RIGHT) playerCol++;

    stepCount++;
}

void Maze::Reset() {
    InitGrid();
    Generate();
    playerRow = 0;
    playerCol = 0;
    stepCount = 0;
}

bool Maze::CheckWin() const {
    return playerRow == endRow && playerCol == endCol;
}

void Maze::Draw() const {
    int offsetX = 60;
    int offsetY = 60;

    // 绘制墙壁
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int x = offsetX + c * cellSize;
            int y = offsetY + r * cellSize;

            Color wallColor = {80, 80, 80, 255};

            if (grid[r][c].wall[UP])
                DrawLine(x, y, x + cellSize, y, wallColor);
            if (grid[r][c].wall[RIGHT])
                DrawLine(x + cellSize, y, x + cellSize, y + cellSize, wallColor);
            if (grid[r][c].wall[DOWN])
                DrawLine(x, y + cellSize, x + cellSize, y + cellSize, wallColor);
            if (grid[r][c].wall[LEFT])
                DrawLine(x, y, x, y + cellSize, wallColor);
        }
    }

    // 绘制起点（绿色）
    DrawCircle(offsetX + cellSize/2, offsetY + cellSize/2, cellSize/3, {76, 175, 80, 255});

    // 绘制终点（红色）
    DrawCircle(offsetX + endCol * cellSize + cellSize/2,
               offsetY + endRow * cellSize + cellSize/2,
               cellSize/3, {244, 67, 54, 255});

    // 绘制玩家（蓝色）
    DrawCircle(offsetX + playerCol * cellSize + cellSize/2,
               offsetY + playerRow * cellSize + cellSize/2,
               cellSize/3 - 2, {33, 150, 243, 255});
}
