#include "maze.h"

enum class GameState { MENU, PLAYING, WIN };

int getDifficultySize(int index) {
    switch (index) {
        case 0: return 8;
        case 1: return 15;
        case 2: return 20;
        default: return 15;
    }
}

const char* getDifficultyName(int index) {
    switch (index) {
        case 0: return "Easy";
        case 1: return "Medium";
        case 2: return "Hard";
        default: return "Medium";
    }
}

const char* getStarMessage(int stars) {
    switch (stars) {
        case 1: return "Good job!";
        case 2: return "Great work!";
        case 3: return "Perfect! Amazing!";
        default: return "";
    }
}

const char* getStarTitle(int stars) {
    switch (stars) {
        case 1: return "1 Star";
        case 2: return "2 Stars";
        case 3: return "3 Stars!";
        default: return "";
    }
}

void DrawStar(int x, int y, int size, Color col) {
    int ptx[5], pty[5];
    const float PI_VAL = 3.14159f;
    for (int i = 0; i < 5; i++) {
        float angle = -PI_VAL/2.f + i * 2.f * PI_VAL / 5.f;
        ptx[i] = x + (int)(cosf(angle) * size);
        pty[i] = y + (int)(sinf(angle) * size);
    }
    DrawLine(ptx[0], pty[0], ptx[2], pty[2], col);
    DrawLine(ptx[2], pty[2], ptx[4], pty[4], col);
    DrawLine(ptx[4], pty[4], ptx[1], pty[1], col);
    DrawLine(ptx[1], pty[1], ptx[3], pty[3], col);
    DrawLine(ptx[3], pty[3], ptx[0], pty[0], col);
}

int main() {
    int difficultyIndex = 1;
    int bestSteps = 0;
    GameState state = GameState::MENU;
    Maze *maze = new Maze(getDifficultySize(difficultyIndex), getDifficultySize(difficultyIndex));

    // 动态窗口大小：基于迷宫尺寸
    int cellSize = std::min(40, 500 / getDifficultySize(difficultyIndex));
    int screenWidth = getDifficultySize(difficultyIndex) * cellSize + 160;
    int screenHeight = getDifficultySize(difficultyIndex) * cellSize + 200;
    (void)screenWidth; (void)screenHeight; // suppress unused warning

    InitWindow(screenWidth, screenHeight, "Maze Game");
    SetTargetFPS(60);

    float moveCooldown = 0.0f;
    const float MOVE_DELAY = 0.12f;
    float elapsedTime = 0.0f;

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        if (state == GameState::MENU) {
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
                difficultyIndex = (difficultyIndex + 1) % 3;
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                difficultyIndex = (difficultyIndex + 2) % 3;
            }
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                int size = getDifficultySize(difficultyIndex);
                int cs = std::min(40, 500 / size);
                SetWindowSize(size * cs + 160, size * cs + 200);
                delete maze;
                maze = new Maze(size, size);
                elapsedTime = 0.0f;
                state = GameState::PLAYING;
            }

            BeginDrawing();
            ClearBackground({26, 26, 46, 255});

            DrawText("MAZE GAME", GetScreenWidth()/2 - MeasureText("MAZE GAME", 40)/2, 100, 40, {255, 255, 255, 255});

            for (int i = 0; i < 3; i++) {
                Color col = (i == difficultyIndex) ? Color{76, 175, 80, 255} : Color{150, 150, 150, 255};
                const char* text = TextFormat("%s [%dx%d]", getDifficultyName(i), getDifficultySize(i), getDifficultySize(i));
                DrawText(text, GetScreenWidth()/2 - MeasureText(text, 24)/2, 220 + i * 50, 24, col);
                if (i == difficultyIndex) {
                    DrawText(">", GetScreenWidth()/2 - MeasureText(text, 24)/2 - 30, 220 + i * 50, 24, {76, 175, 80, 255});
                }
            }

            DrawText("Use UP/DOWN to select, ENTER to start", GetScreenWidth()/2 - MeasureText("Use UP/DOWN to select, ENTER to start", 18)/2, 420, 18, {100, 100, 100, 255});
            DrawText("WASD or Arrow Keys to move", GetScreenWidth()/2 - MeasureText("WASD or Arrow Keys to move", 18)/2, 480, 18, {100, 100, 100, 255});

            EndDrawing();
            continue;
        }

        if (state == GameState::PLAYING) {
            elapsedTime += delta;
            moveCooldown -= delta;

            if (moveCooldown <= 0) {
                if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
                    maze->MovePlayer(UP);
                    moveCooldown = MOVE_DELAY;
                } else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
                    maze->MovePlayer(DOWN);
                    moveCooldown = MOVE_DELAY;
                } else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
                    maze->MovePlayer(LEFT);
                    moveCooldown = MOVE_DELAY;
                } else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
                    maze->MovePlayer(RIGHT);
                    moveCooldown = MOVE_DELAY;
                }
            }

            if (maze->CheckWin()) {
                state = GameState::WIN;
                bestSteps = maze->GetStepCount();
            }

            if (IsKeyPressed(KEY_ESCAPE)) {
                state = GameState::MENU;
            }
        }

        if (state == GameState::WIN) {
            if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_SPACE)) {
                delete maze;
                maze = new Maze(getDifficultySize(difficultyIndex), getDifficultySize(difficultyIndex));
                elapsedTime = 0.0f;
                state = GameState::PLAYING;
            }
            if (IsKeyPressed(KEY_ESCAPE)) {
                state = GameState::MENU;
            }
        }

        BeginDrawing();
        ClearBackground({40, 40, 40, 255});

        maze->Draw();

        DrawText("Steps:", 20, 20, 20, {200, 200, 200, 255});
        DrawText(TextFormat("%d", maze->GetStepCount()), 100, 20, 20, {255, 255, 255, 255});

        DrawText(TextFormat("Time: %.1fs", elapsedTime), 20, 50, 20, {255, 200, 100, 255});

        DrawText(TextFormat("Difficulty: %s", getDifficultyName(difficultyIndex)), 20, 80, 16, {150, 150, 150, 255});

        // 显示收集的星星
        int starY = 110;
        DrawText("Stars:", 20, starY, 16, {255, 215, 0, 255});
        for (int i = 0; i < 3; i++) {
            Color sc = (i < maze->GetCollectedStars()) ? Color{255, 215, 0, 255} : Color{80, 80, 80, 255};
            DrawStar(80 + i * 25, starY + 8, 10, sc);
        }

        DrawText("WASD/Arrows: move | ESC: menu", 20, GetScreenHeight() - 30, 16, {120, 120, 120, 255});

        if (state == GameState::WIN) {
            int stars = maze->GetCollectedStars();
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0, 0, 0, 200});

            // 星级标题
            DrawText(getStarTitle(stars), GetScreenWidth()/2 - MeasureText(getStarTitle(stars), 36)/2, GetScreenHeight()/2 - 120, 36, {255, 215, 0, 255});

            // 显示星星
            for (int i = 0; i < 3; i++) {
                Color sc = (i < stars) ? Color{255, 215, 0, 255} : Color{80, 80, 80, 255};
                DrawStar(GetScreenWidth()/2 - 40 + i * 40, GetScreenHeight()/2 - 80, 15, sc);
            }

            DrawText(getStarMessage(stars), GetScreenWidth()/2 - MeasureText(getStarMessage(stars), 24)/2, GetScreenHeight()/2 - 40, 24, {200, 255, 200, 255});
            DrawText(TextFormat("Steps: %d", bestSteps), GetScreenWidth()/2 - MeasureText(TextFormat("Steps: %d", bestSteps), 22)/2, GetScreenHeight()/2, 22, {255, 255, 255, 255});
            DrawText(TextFormat("Time: %.1fs", elapsedTime), GetScreenWidth()/2 - MeasureText(TextFormat("Time: %.1fs", elapsedTime), 22)/2, GetScreenHeight()/2 + 30, 22, {255, 200, 100, 255});
            DrawText("SPACE or R: Next maze | ESC: Menu", GetScreenWidth()/2 - MeasureText("SPACE or R: Next maze | ESC: Menu", 18)/2, GetScreenHeight()/2 + 80, 18, {200, 200, 200, 255});
        }

        EndDrawing();
    }

    delete maze;
    CloseWindow();
    return 0;
}
