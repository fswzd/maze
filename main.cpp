#include "maze.h"

enum class GameState { PLAYING, WIN };

int main() {
    const int screenWidth = 720;
    const int screenHeight = 520;

    InitWindow(screenWidth, screenHeight, "Maze Game");
    SetTargetFPS(60);

    Maze maze(11, 15);
    GameState state = GameState::PLAYING;
    int bestSteps = 0;
    float moveCooldown = 0.0f;
    const float MOVE_DELAY = 0.12f;

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        if (state == GameState::PLAYING) {
            moveCooldown -= delta;

            if (moveCooldown <= 0) {
                if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
                    maze.MovePlayer(UP);
                    moveCooldown = MOVE_DELAY;
                } else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
                    maze.MovePlayer(DOWN);
                    moveCooldown = MOVE_DELAY;
                } else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
                    maze.MovePlayer(LEFT);
                    moveCooldown = MOVE_DELAY;
                } else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
                    maze.MovePlayer(RIGHT);
                    moveCooldown = MOVE_DELAY;
                }
            }

            if (maze.CheckWin()) {
                state = GameState::WIN;
                bestSteps = maze.GetStepCount();
            }
        }

        if (state == GameState::WIN && IsKeyPressed(KEY_R)) {
            maze.Reset();
            state = GameState::PLAYING;
        }
        if (state == GameState::WIN && IsKeyPressed(KEY_SPACE)) {
            maze.Reset();
            state = GameState::PLAYING;
        }

        BeginDrawing();
        ClearBackground({40, 40, 40, 255});

        maze.Draw();

        DrawText("Steps:", 20, 20, 20, {200, 200, 200, 255});
        DrawText(TextFormat("%d", maze.GetStepCount()), 90, 20, 20, {255, 255, 255, 255});

        DrawText("WASD or Arrow Keys to move", 20, 480, 18, {150, 150, 150, 255});

        if (state == GameState::WIN) {
            DrawRectangle(0, 0, screenWidth, screenHeight, {0, 0, 0, 200});
            DrawText("YOU WIN!", screenWidth/2 - 80, screenHeight/2 - 60, 40, {76, 175, 80, 255});
            DrawText(TextFormat("Steps: %d", bestSteps), screenWidth/2 - 60, screenHeight/2, 24, {255, 255, 255, 255});
            DrawText("Press SPACE or R to restart", screenWidth/2 - 140, screenHeight/2 + 50, 18, {200, 200, 200, 255});
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
