#include <cassert>
#include <iostream>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

enum class Tile { Empty,
                  SnakeBody,
                  SnakeHead,
                  Apple };

enum class Direction { Up,
                       Down,
                       Left,
                       Right };

struct Point {
    int y;
    int x;

    bool operator==(const Point &o) const { return y == o.y && x == o.x; }
    bool operator!=(const Point &o) const { return !(*this == o); }
};

constexpr std::string_view directionNames[] = {"Up", "Down", "Left", "Right"};
constexpr Point directionOffsets[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

constexpr bool directionIsOpposite(Direction dir1, Direction dir2) {
    switch (dir1) {
    case Direction::Up:
        return dir2 == Direction::Down;
    case Direction::Down:
        return dir2 == Direction::Up;
    case Direction::Left:
        return dir2 == Direction::Right;
    case Direction::Right:
        return dir2 == Direction::Left;
    }
    return false;
}

Direction
fromChar(char c) {
    switch (c) {
    case 'w':
        return Direction::Up;
    case 's':
        return Direction::Down;
    case 'a':
        return Direction::Left;
    case 'd':
        return Direction::Right;
    default:
        throw std::invalid_argument("Direction needs to be wasd.");
    }
}

struct Grid {
    const int height;
    const int width;

    Grid(int height, int width) : height(height), width(width) {
    }
};

class Game {
    static constexpr std::string_view emptyChar{" "};
    static constexpr std::string_view snakeBodyChar{"#"};
    static constexpr std::string_view snakeHeadChar{"Ö"};
    static constexpr std::string_view appleChar{"@"};

    enum class Mode { Timer,
                      Manual };

    Grid grid;
    Mode mode;

    Point snakeHead;
    std::vector<Point> snakeBody;
    std::optional<Point> apple;
    Direction direction;

    bool gameLost = false;
    bool gameWon = false;

  public:
    Game(int height, int width, Mode mode = Mode::Manual) : grid(height, width), mode(mode) {
        snakeHead = {height / 2, width / 2};
        snakeBody.push_back({height / 2, width / 2 - 1});
        direction = Direction::Right;
        spawnApple();

        assert(isInGrid(*apple));
        assert(isInGrid(snakeHead));
        for (auto &body : snakeBody)
            assert(isInGrid(body));
    }

    void start() {
        if (mode == Mode::Manual) {
            startManualMode();
        } else if (mode == Mode::Timer) {
            startTimerMode();
        }
    }

    void startManualMode() {
        render();
        while (!gameLost && !gameWon) {
            Direction newDirection = readInput();
            if (directionIsOpposite(direction, newDirection)) {
                std::cout << "Direction is invalid.\n";
                continue;
            }
            direction = newDirection;
            moveSnake();
            render();
        }
        if (gameWon) {
            std::cout << "Congrats! Game Won!\n";
        }
        if (gameLost) {
            std::cout << "Game Lost!\n";
        }
    }

    void startTimerMode() {
    }

  private:
    void render() {
        using std::cout;
        for (int i = 0; i < grid.width + 2; ++i) {
            cout << "-";
        }
        cout << "\n";
        for (int y = 0; y < grid.height; ++y) {
            cout << "|";
            for (int x = 0; x < grid.width; ++x) {
                Point p{y, x};
                cout << getPrintableChar(getTile(p));
            }
            cout << "|" << "\n";
        }
        for (int i = 0; i < grid.width + 2; ++i) {
            cout << "-";
        }
        cout << "\n";
    }

    Direction readInput() {
        while (true) {
            std::cout << "Which direction will you move? wasd: ";
            char input;
            std::cin >> input;
            try {
                Direction dir = fromChar(input);
                return dir;
            } catch (std::invalid_argument e) {
                std::cout << e.what() << "\n";
            }
        }
    }

    void moveSnake() {
        auto [dy, dx] = directionOffsets[static_cast<int>(direction)];
        Point newHead = {snakeHead.y + dy, snakeHead.x + dx};
        snakeBody.insert(snakeBody.begin(), snakeHead);

        Tile tile = getTile(newHead);

        assert(tile != Tile::SnakeHead);
        snakeHead = newHead;

        if (tile == Tile::SnakeBody && snakeBody.back() != newHead) {
            gameLost = true;
            return;
        }
        if (!isInGrid(newHead)) {
            gameLost = true;
            return;
        }

        if (tile == Tile::Apple) {
            apple = {};
            spawnApple();
        } else {
            snakeBody.pop_back();
        }
    }

    void spawnApple() {
        // Only spawn when the apple isn't on the board
        assert(!apple);
        // We count the number of empty tiles and generate a random number in that range
        int numEmptyTiles = grid.height * grid.width - snakeBody.size() - 1;
        std::cout << numEmptyTiles << "\n";
        if (numEmptyTiles <= 0) {
            gameWon = true;
            return;
        }

        std::default_random_engine engine;
        std::uniform_int_distribution distribution{0, numEmptyTiles - 1};
        int targetTileNum = distribution(engine);

        int numPassedTiles = 0;
        // Walk through the board to count which point this chosen tile num corresponds to
        for (int x = 0; x < grid.width; ++x) {
            for (int y = 0; y < grid.height; ++y) {
                Point p{y, x};
                if (getTile(p) == Tile::Empty) {
                    if (targetTileNum == numPassedTiles) {
                        apple = p;
                        return;
                    }
                    numPassedTiles++;
                }
            }
        }
        assert(false);
    }

    Tile getTile(Point p) {
        if (apple && *apple == p)
            return Tile::Apple;
        if (snakeHead == p)
            return Tile::SnakeHead;
        for (auto &snakeTile : snakeBody)
            if (snakeTile == p)
                return Tile::SnakeBody;
        return Tile::Empty;
    }

    bool isInGrid(Point p) {
        if (p.x < 0 || p.x >= grid.width || p.y < 0 || p.y >= grid.height) {
            return false;
        }
        return true;
    }

    std::string_view getPrintableChar(Tile t) {
        switch (t) {
        case Tile::Empty:
            return emptyChar;
        case Tile::SnakeBody:
            return snakeBodyChar;
        case Tile::SnakeHead:
            return snakeHeadChar;
        case Tile::Apple:
            return appleChar;
        }
    }
};

int main() {
    Game g{5, 5};
    g.start();
}
