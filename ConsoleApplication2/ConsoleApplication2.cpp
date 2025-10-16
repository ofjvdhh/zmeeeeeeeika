#include <iostream>
#include <conio.h>  // Для _kbhit() и _getch()
#include <windows.h>  // Для SetConsoleCursorPosition
#include <deque>

using namespace std;

enum Direction { UP, DOWN, LEFT, RIGHT };

class Snake {
public:
    int width, height;
    deque<pair<int, int>> body;
    Direction dir;

    Snake(int startX, int startY, int width, int height)
        : width(width), height(height), dir(RIGHT) {
        body.push_front({ startX, startY });
    }

    void move() {
        pair<int, int> newHead = body.front();

        switch (dir) {
        case UP:    newHead.second--; break;
        case DOWN:  newHead.second++; break;
        case LEFT:  newHead.first--; break;
        case RIGHT: newHead.first++; break;
        }

        // Сдвигаем все тело змейки
        body.push_front(newHead);  // Добавляем новый сегмент головы

        // Удаляем последний сегмент, если не съели еду
        if (body.size() > 1) {
            body.pop_back();
        }
    }

    void grow() {
        // Увеличиваем длину змейки
        body.push_front(body.front());
    }

    void changeDirection(Direction newDir) {
        // Направление змейки не может быть противоположным текущему
        if ((dir == UP && newDir != DOWN) ||
            (dir == DOWN && newDir != UP) ||
            (dir == LEFT && newDir != RIGHT) ||
            (dir == RIGHT && newDir != LEFT)) {
            dir = newDir;
        }
    }

    bool checkCollision() {
        // Столкновение со стеной
        if (body.front().first < 0 || body.front().second < 0 ||
            body.front().first >= width || body.front().second >= height) {
            return true;
        }

        // Столкновение с телом змейки
        for (size_t i = 1; i < body.size(); i++) {
            if (body[i] == body.front()) {
                return true;
            }
        }
        return false;
    }

    pair<int, int> getHead() {
        return body.front();
    }

    deque<pair<int, int>> getBody() {
        return body;
    }
};

class Food {
public:
    int x, y;

    Food(int width, int height) {
        respawn(width, height);
    }

    void respawn(int width, int height) {
        x = rand() % width;
        y = rand() % height;
    }
};

class Game {
private:
    int boardWidth, boardHeight;
    Snake snake;
    Food food;

    void clearScreen() {
        // Перемещаем курсор в верхний левый угол
        COORD coord = { 0, 0 };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }

public:
    Game(int width, int height)
        : boardWidth(width), boardHeight(height), snake(width / 2, height / 2, width, height), food(width, height) {
    }

    void draw() {
        clearScreen();  // Очищаем экран, но не полностью, а просто перемещаем курсор в начало

        // Рисуем игровое поле
        for (int i = 0; i < boardHeight; i++) {
            for (int j = 0; j < boardWidth; j++) {
                bool printed = false;

                // Рисуем тело змейки
                for (const auto& segment : snake.getBody()) {
                    if (segment.first == j && segment.second == i) {
                        cout << "O";
                        printed = true;
                        break;
                    }
                }

                // Рисуем еду
                if (!printed && food.x == j && food.y == i) {
                    cout << "s";
                    printed = true;
                }

                // Пустые клетки
                if (!printed) {
                    cout << ".";
                }
            }
            cout << endl;
        }
    }

    void input() {
        if (_kbhit()) {
            char current = _getch();
            switch (current) {
            case 'w': snake.changeDirection(UP); break;
            case 's': snake.changeDirection(DOWN); break;
            case 'a': snake.changeDirection(LEFT); break;
            case 'd': snake.changeDirection(RIGHT); break;
            case 'q': snake.grow(); break;  // Для отладки: нажатие 'q' увеличивает длину
            }
        }
    }

    void logic() {
        snake.move();

        // Проверка на столкновение с собой или стеной
        if (snake.checkCollision()) {
            snake = Snake(boardWidth / 2, boardHeight / 2, boardWidth, boardHeight);  // Перезапуск игры
        }

        // Если змейка съела еду
        if (snake.getHead().first == food.x && snake.getHead().second == food.y) {
            food.respawn(boardWidth, boardHeight);  // Перемещаем еду
            snake.grow();  // Увеличиваем длину змейки
        }
    }

    void run() {
        while (true) {
            draw();
            input();
            logic();
            Sleep(100);  // Задержка для нормальной скорости игры
        }
    }
};

int main() {
    Game game(20, 10);  // Игровое поле 20x10
    game.run();
    return 0;
}
