#include <raylib.h>
#include <vector>

constexpr int SCREEN_HEIGHT = 600;
constexpr int SCREEN_WIDTH = 300;
constexpr int ROW_NUMBER = 20;
constexpr int COLUMN_NUMBER = 10;
constexpr int CELL_SIZE = 30;


struct Map {
    int mapArr[COLUMN_NUMBER][ROW_NUMBER]= {0};

    void drawMap() {
        //Draw vertical grid lines
        for (int i = 0; i <= SCREEN_WIDTH; i+= CELL_SIZE) {
            DrawLine(i, 0, i, SCREEN_HEIGHT, BLACK);
        }

        //Draw horizontal grid lines
        for (int i = 0; i <= SCREEN_HEIGHT; i+= CELL_SIZE) {
            DrawLine(0, i, SCREEN_WIDTH, i, BLACK);
        }

        for (int i = 0; i < COLUMN_NUMBER; i++) {
            for (int j = 0; j < ROW_NUMBER; j++) {
                if (mapArr[i][j] == 1) {
                    DrawRectangle(i * CELL_SIZE, j * CELL_SIZE,
            CELL_SIZE, CELL_SIZE, RED);
                }
            }
        }
    }

    void updateMap(std::vector<Vector2> shapePosition) {
        for (Vector2 i: shapePosition) {
            mapArr[static_cast<int>(i.x)][static_cast<int>(i.y)] = 1;
        }
    }

};

struct Shape {
    std::vector<Vector2> shapePosition = {{4, 0}};

    void drawShape() {
        DrawRectangle(static_cast<int>(shapePosition[0].x) * CELL_SIZE, static_cast<int>(shapePosition[0].y) * CELL_SIZE,
            CELL_SIZE, CELL_SIZE, RED);
    }

    void updateShapePosition() {
        for (auto&[x, y] : shapePosition) {
            y++;
        }
    }

    bool checkCollision(int mapArr[10][20]) {
        for (Vector2 i: shapePosition) {
            if (i.y == ROW_NUMBER - 1 || mapArr[static_cast<int>(i.x)][static_cast<int>(i.y) + 1] == 1) return true;
        }
        return false;
    }

};

struct Game {
    Map map;
    Shape shape = Shape();

    void draw() {
        map.drawMap();
        shape.drawShape();
    }

    void update() {
        if (shape.checkCollision(map.mapArr) == true) {
            map.updateMap(shape.shapePosition);
            shape = Shape();
        }else {
            shape.updateShapePosition();
        }
    }
};

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Tetris");
    SetTargetFPS(60);

    Game game = Game();

    float timer = 0.0f;
    constexpr float dropInterval = 0.5f;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        timer += GetFrameTime();
        if (timer >= dropInterval) {
            timer = 0.0f;
            game.update();
        }

        game.draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
