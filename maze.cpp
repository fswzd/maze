#include "maze.h"

Maze::Maze(int rows, int cols) : rows(rows), cols(cols), stepCount(0), collectedStars(0), rng(std::random_device{}()) {
    cellSize = std::min(40, 500 / std::max(rows, cols));
    playerRow = 0;
    playerCol = 0;
    endRow = rows - 1;
    endCol = cols - 1;
    InitGrid();
    Generate();
    GenerateStars();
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

void Maze::GenerateStars() {
    starPositions.clear();
    starCollected.clear();
    std::vector<std::pair<int, int>> candidates;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if ((r == 0 && c == 0) || (r == endRow && c == endCol)) continue;
            candidates.push_back({r, c});
        }
    }

    std::shuffle(candidates.begin(), candidates.end(), rng);
    for (int i = 0; i < 3 && i < (int)candidates.size(); i++) {
        starPositions.push_back(candidates[i]);
        starCollected.push_back(false);
    }
}

void Maze::CheckStarCollection() {
    for (int i = 0; i < (int)starPositions.size(); i++) {
        if (!starCollected[i] && playerRow == starPositions[i].first && playerCol == starPositions[i].second) {
            starCollected[i] = true;
            collectedStars++;
        }
    }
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
    CheckStarCollection();
}

void Maze::Reset(int newRows, int newCols) {
    if (newRows > 0 && newCols > 0) {
        rows = newRows;
        cols = newCols;
        endRow = rows - 1;
        endCol = cols - 1;
        cellSize = std::min(40, 500 / std::max(rows, cols));
    }
    InitGrid();
    Generate();
    GenerateStars();
    playerRow = 0;
    playerCol = 0;
    stepCount = 0;
    collectedStars = 0;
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

    // 绘制终点（红色五角星）
    int cx = offsetX + endCol * cellSize + cellSize/2;
    int cy = offsetY + endRow * cellSize + cellSize/2;
    int r = cellSize/3;
    DrawCircle(cx, cy, r, {244, 67, 54, 180}); // 红色半透明背景
    int ptx[5], pty[5];
    const float PI_VAL = 3.14159f;
    for (int i = 0; i < 5; i++) {
        float angle = -PI_VAL/2.f + i * 2.f * PI_VAL / 5.f;
        ptx[i] = cx + (int)(cosf(angle) * r);
        pty[i] = cy + (int)(sinf(angle) * r);
    }
    Color starColor = {244, 67, 54, 255};
    // 五角星五条边，每条画两次加粗
    DrawLine(ptx[0], pty[0], ptx[2], pty[2], starColor); DrawLine(ptx[0]+1, pty[0], ptx[2]+1, pty[2], starColor);
    DrawLine(ptx[2], pty[2], ptx[4], pty[4], starColor); DrawLine(ptx[2]+1, pty[2], ptx[4]+1, pty[4], starColor);
    DrawLine(ptx[4], pty[4], ptx[1], pty[1], starColor); DrawLine(ptx[4]+1, pty[4], ptx[1]+1, pty[1], starColor);
    DrawLine(ptx[1], pty[1], ptx[3], pty[3], starColor); DrawLine(ptx[1]+1, pty[1], ptx[3]+1, pty[3], starColor);
    DrawLine(ptx[3], pty[3], ptx[0], pty[0], starColor); DrawLine(ptx[3]+1, pty[3], ptx[0]+1, pty[0], starColor);

    // 绘制玩家（蓝色）
    DrawCircle(offsetX + playerCol * cellSize + cellSize/2,
               offsetY + playerRow * cellSize + cellSize/2,
               cellSize/3 - 2, {33, 150, 243, 255});

    // 绘制黄色星星
    for (int i = 0; i < (int)starPositions.size(); i++) {
        if (!starCollected[i]) {
            int sx = offsetX + starPositions[i].second * cellSize + cellSize/2;
            int sy = offsetY + starPositions[i].first * cellSize + cellSize/2;
            int sr = cellSize/4;
            int ptx[5], pty[5];
            const float PI_VAL = 3.14159f;
            for (int j = 0; j < 5; j++) {
                float angle = -PI_VAL/2.f + j * 2.f * PI_VAL / 5.f;
                ptx[j] = sx + (int)(cosf(angle) * sr);
                pty[j] = sy + (int)(sinf(angle) * sr);
            }
            Color yellowStar = {255, 215, 0, 255};
            DrawLine(ptx[0], pty[0], ptx[2], pty[2], yellowStar);
            DrawLine(ptx[2], pty[2], ptx[4], pty[4], yellowStar);
            DrawLine(ptx[4], pty[4], ptx[1], pty[1], yellowStar);
            DrawLine(ptx[1], pty[1], ptx[3], pty[3], yellowStar);
            DrawLine(ptx[3], pty[3], ptx[0], pty[0], yellowStar);
        }
    }
}
