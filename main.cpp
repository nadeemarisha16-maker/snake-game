#include "raylib.h"
#include <vector>

Vector2 GenerateFoodPosition(const std::vector<Vector2>& snake, int columns, int rows)
{
    int foodX;
    int foodY;
    bool foodOnSnake;

    do
    {
        foodX = GetRandomValue(0, columns - 1);
        foodY = GetRandomValue(0, rows - 1);

        foodOnSnake = false;

        for (const Vector2& segment : snake)
        {
            if (segment.x == foodX && segment.y == foodY)
            {
                foodOnSnake = true;
                break;
            }
        }

    } while (foodOnSnake);

    return {static_cast<float>(foodX), static_cast<float>(foodY)};
}

void handleInput(int& directionX, int& directionY) {
    if (IsKeyDown(KEY_RIGHT) && directionX != -1)
    {
        directionX = 1;
        directionY = 0;
    }
    else if (IsKeyDown(KEY_LEFT) && directionX != 1)
    {
        directionX = -1;
        directionY = 0;
    }
    else if (IsKeyDown(KEY_UP) && directionY != 1)
    {
        directionX = 0;
        directionY = -1;
    }
    else if (IsKeyDown(KEY_DOWN) && directionY != -1)
    {
        directionX = 0;
        directionY = 1;
    }

}

Vector2 MoveSnake(std::vector<Vector2>& snake, int directionX, int directionY)
{
    // Save the tail's old position
    Vector2 previousTail = snake[snake.size() - 1];

    // Move the body
    for (int i = static_cast<int>(snake.size()) - 1; i > 0; i--)
    {
        snake[i] = snake[i - 1];
    }

    // Move the head
    snake[0].x += directionX;
    snake[0].y += directionY;

    return previousTail;

}

bool CheckFoodCollision(const std::vector<Vector2>& snake, Vector2& food)
{
    // Check whether the head overlaps the food
    if (snake[0].x == food.x && snake[0].y == food.y)
    {
        return true;
    }
    return false;
}

bool CheckWallCollision(const std::vector<Vector2>& snake,
                        int columns, int rows)
{
    return snake[0].x < 0 ||
           snake[0].x >= columns ||
           snake[0].y < 0 ||
           snake[0].y >= rows;
}

bool CheckSelfCollision(const std::vector<Vector2>& snake)
{
    for (int i = 1; i < static_cast<int>(snake.size()); i++)
    {
        if (snake[0].x == snake[i].x &&
            snake[0].y == snake[i].y)
        {
            return true;
        }
    }

    return false;
}

int main()
{
    // Window settings
    const int screenWidth = 800;
    const int screenHeight = 600;

    // Grid settings
    const int cellSize = 20;
    const int columns = screenWidth / cellSize;
    const int rows = screenHeight / cellSize;

    // Game over
    bool gameOver = false;
    int score = 0;

    // Snake segments (head first, tail last)
    std::vector<Vector2> snake = {
        {20, 15},
        {19, 15},
        {18, 15}
    };

    int foodX = GetRandomValue(0, columns - 1);
    int foodY = GetRandomValue(0, rows - 1);

    // Movement settings
    float moveTimer = 0.0f;
    const float moveInterval = 0.25f;

    int directionX = 1;
    int directionY = 0;

    InitWindow(screenWidth, screenHeight, "My Snake Game");
    SetTargetFPS(60);

    Vector2 food = GenerateFoodPosition(snake, columns, rows);

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        moveTimer += deltaTime;

        // Handle input
        handleInput(directionX, directionY);

        // Move snake at fixed intervals
        if (moveTimer >= moveInterval)
        {
            Vector2 previousTail = MoveSnake(snake, directionX, directionY);

            // Check if food was eaten
            if (CheckFoodCollision(snake, food))
            {
                snake.push_back(previousTail);
                score++;
                food = GenerateFoodPosition(snake, columns, rows);
            }

            if (CheckWallCollision(snake, columns, rows))
            {
                gameOver = true;
            }

            if (CheckSelfCollision(snake))
            {
                gameOver = true;
            }

            moveTimer = 0.0f;
        }

        // Drawing
        BeginDrawing();

        ClearBackground(BLACK);

        // Draw grid
        for (int x = 0; x < screenWidth; x += cellSize)
        {
            DrawLine(x, 0, x, screenHeight, DARKGRAY);
        }

        for (int y = 0; y < screenHeight; y += cellSize)
        {
            DrawLine(0, y, screenWidth, y, DARKGRAY);
        }

        // Draw snake
        for (const Vector2& segment : snake)
        {
            DrawRectangle(
                static_cast<int>(segment.x) * cellSize,
                static_cast<int>(segment.y) * cellSize,
                cellSize,
                cellSize,
                GREEN
            );
        }

        // Draw food
        DrawRectangle(
            static_cast<int>(food.x) * cellSize,
            static_cast<int>(food.y) * cellSize,
            cellSize,
            cellSize,
            RED
        );

        // Add score
        DrawText(TextFormat("Score: %i", score), 10, 10, 25, WHITE); // %i is a placeholder for an int

        if (gameOver)
        {
            DrawText("GAME OVER", 280, 250, 40, RED);
            DrawText("Final Score:", 320, 310, 25, WHITE);
            DrawText(TextFormat("%i", score), 390, 350, 25, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
