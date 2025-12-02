#include <vector>
#include <SFML/Graphics.hpp>
#include <random>

class GameBoard {
public:
    struct Cell {
        bool isMine = false; 
        bool isRevealed = false; 
        int neighboringMines = 0; 
        bool isFlagged = false; 

    };
    bool isWin = false;
    bool gameOver = false;
    bool writeTrue = false;
    int remainingMines;
    int getRemainingMines() const {
        return remainingMines;
    }

    GameBoard(int width, int height, int mines)
        : width(width), height(height), mines(mines), remainingMines(mines) {
        reset();
    }
    void reset() {
        board.assign(height, std::vector<Cell>(width));
        placeMines();
        calculateNeighboringMines();
        remainingMines = mines;
        gameOver = false;
        isWin = false;
        writeTrue = false;
    }

    void reveal(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height || board[y][x].isRevealed || board[y][x].isFlagged)
            return;

        board[y][x].isRevealed = true;

        if (board[y][x].isMine) {
            gameOver = true;  
            revealAllBombs();  
            return;
        }
        if (board[y][x].neighboringMines == 0 && !board[y][x].isMine) {
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    reveal(x + dx, y + dy);
                }
            }
        }
        checkWinCondition();
    }
    void checkWinCondition() {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (!board[y][x].isMine && !board[y][x].isRevealed) {
                    return; 
                }
            }
        }
        writeTrue = true;
        isWin = true;
        gameOver = true; 
    }

    void revealAllBombs() {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (board[y][x].isMine) {  
                    board[y][x].isRevealed = true;  
                }
            }
        }
        gameOver = true;
    }
    void toggleFlag(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height || board[y][x].isRevealed)
            return;

        if (board[y][x].isFlagged) {
            board[y][x].isFlagged = false;
            remainingMines++;  
        }
        else {
            board[y][x].isFlagged = true;
            remainingMines--;  
        }

    }


    const std::vector<std::vector<Cell>>& getBoard() const {
        return board;
    }

private:
    int width, height, mines;
    std::vector<std::vector<Cell>> board;

    void placeMines() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distWidth(0, width - 1);
        std::uniform_int_distribution<> distHeight(0, height - 1);

        int placedMines = 0;
        while (placedMines < mines) {
            int x = distWidth(gen);
            int y = distHeight(gen);

            if (!board[y][x].isMine) {
                board[y][x].isMine = true;
                ++placedMines;
            }
        }
    }

    void calculateNeighboringMines() {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (board[y][x].isMine) continue;

                int mineCount = 0;
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx >= 0 && nx < width && ny >= 0 && ny < height && board[ny][nx].isMine) {
                            ++mineCount;
                        }
                    }
                }
                board[y][x].neighboringMines = mineCount;
            }
        }
    }
};