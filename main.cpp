#include <raylib.h>
#include <vector>
#include <random>

constexpr int SCREEN_HEIGHT = 600;
constexpr int SCREEN_WIDTH = 300;
constexpr int ROW_NUMBER = 20;
constexpr int COLUMN_NUMBER = 10;
constexpr int CELL_SIZE = 30;

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> distrib(1, 7);


struct Map {
    int mapArr[ROW_NUMBER][COLUMN_NUMBER]= {0};

    void drawMap() {
        //Draw vertical grid lines
        for (int i = 0; i <= SCREEN_WIDTH; i+= CELL_SIZE) {
            DrawLine(i, 0, i, SCREEN_HEIGHT, BLACK);
        }

        //Draw horizontal grid lines
        for (int i = 0; i <= SCREEN_HEIGHT; i+= CELL_SIZE) {
            DrawLine(0, i, SCREEN_WIDTH, i, BLACK);
        }

        //Draw the current state of the map by checking mapArr[][]
        for (int i = 0; i < COLUMN_NUMBER; i++) {
            for (int j = 0; j < ROW_NUMBER; j++) {
                if (mapArr[j][i] == 1) {
                    DrawRectangle(i * CELL_SIZE, j * CELL_SIZE,
            CELL_SIZE, CELL_SIZE, RED);
                }
            }
        }
    }

    void updateMap(const std::vector<Vector2>& shapePosition) {
        for (Vector2 i: shapePosition) {
            mapArr[static_cast<int>(i.y)][static_cast<int>(i.x)] = 1;
        }

        for (int i = ROW_NUMBER - 1; i >= 0; i--) {
            bool deleteRow = true;
            for (int j = 0; j < COLUMN_NUMBER; j++) {
                if (mapArr[i][j] == 0) {
                    deleteRow = false;
                    break;
                }
            }

            if (deleteRow == true) {
                printf("Deleting a row!!!");
                for (int k = 0; k < COLUMN_NUMBER; k++) {
                    mapArr[i][k] = 0;
                }

                shiftRowsDown(i);
            }
        }
    }

    void shiftRowsDown(int i) {
        for (; i > 0; i--) {
            for (int j = 0; j < COLUMN_NUMBER; j++) {
                mapArr[i][j] = mapArr[i-1][j];
            }
        }
    }

};

struct Shape {
    std::vector<Vector2> shapePosition;

    Shape() {


        int shapeType = distrib(gen);

        switch (shapeType) {
            case 1:
                shapePosition = {{3, 0}, {4, 0}, {5, 0}, {6, 0}};
                break;
            case 2:
                shapePosition = {{4, 0}, {4, 1}, {3, 1}, {5, 1}};
                break;
            case 3:
                shapePosition = {{4, 0}, {5, 0}, {4, 1}, {5, 1}};
                break;
            case 4:
                shapePosition = {{4, 0}, {5, 0}, {5, 1}, {6, 1}};
                break;
            case 5:
                shapePosition = {{4, 0}, {5, 0}, {4, 1}, {3, 1}};
                break;
            case 6:
                shapePosition = {{4, 0}, {5, 0}, {6, 0}, {4, 1}};
                break;
            case 7:
                shapePosition = {{4, 0}, {5, 0}, {6, 0}, {6, 1}};
                break;
            default:
                break;
        }
    }

    void drawShape() {
        for (Vector2 i: shapePosition) {
            DrawRectangle(static_cast<int>(i.x) * CELL_SIZE, static_cast<int>(i.y) * CELL_SIZE,
            CELL_SIZE, CELL_SIZE, RED);
        }

    }

    void updateShapePosition() {
        for (auto&[x, y] : shapePosition) {
            y++;
        }
    }

    bool checkDownCollision(int mapArr[ROW_NUMBER][COLUMN_NUMBER]) {
        for (Vector2 i: shapePosition) {
            if (i.y == ROW_NUMBER - 1 || mapArr[static_cast<int>(i.y) + 1][static_cast<int>(i.x)] == 1) return true;
        }
        return false;
    }

    bool canMoveLeft(int mapArr[ROW_NUMBER][COLUMN_NUMBER]) {
        for (Vector2 i: shapePosition) {
            if (i.x-1 < 0 || mapArr[static_cast<int>(i.y)][static_cast<int>(i.x)-1] == 1) {
                return false;
            }
        }
        return true;
    }

    bool canMoveRight(int mapArr[ROW_NUMBER][COLUMN_NUMBER]) {
        for (Vector2 i: shapePosition) {
            if (i.x+1 > COLUMN_NUMBER - 1 || mapArr[static_cast<int>(i.y)][static_cast<int>(i.x)+1] == 1) {
                return false;
            }
        }
        return true;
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
        if (shape.checkDownCollision(map.mapArr) == true) {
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

        if (IsKeyPressed(KEY_LEFT) && game.shape.canMoveLeft(game.map.mapArr) == true) {
            for (Vector2 &i: game.shape.shapePosition) {
                i.x -= 1;
            }
        }

        if (IsKeyPressed(KEY_RIGHT) && game.shape.canMoveRight(game.map.mapArr) == true) {
            for (Vector2 &i: game.shape.shapePosition) {
                i.x += 1;
            }
        }

        if (IsKeyPressedRepeat(KEY_SPACE) || IsKeyPressedRepeat(KEY_DOWN)) {
            game.update();
        }

        game.draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}