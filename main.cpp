#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "board.h"

enum class Scene {
    Menu,
    Game
};

std::string scoreboardData = "";

std::string reloadScoreboard() {
    scoreboardData = "";
    scoreboardData = "Ostatnie gry:\n";
    std::fstream scoreboardFile;
    scoreboardFile.open("scoreboard.txt", std::ios::in);

    std::string line;


    for (int i = 0; i < 5; i++) {
        std::getline(scoreboardFile, line);
        scoreboardData += line + "\n";
    }

    scoreboardFile.close();

    return scoreboardData;
}

void prependToFile(const std::string& fileName, const std::string& textToAdd) {
    std::ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku do odczytu: " << fileName << std::endl;
        return;
    }

    std::vector<std::string> fileLines;
    std::string line;
    while (std::getline(inputFile, line)) {
        fileLines.push_back(line);
    }
    inputFile.close();

    std::ofstream outputFile(fileName);
    if (!outputFile.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku do zapisu: " << fileName << std::endl;
        return;
    }

    outputFile << textToAdd << std::endl;

    for (const auto& existingLine : fileLines) {
        outputFile << existingLine << std::endl;
    }

    outputFile.close();
}



int main()
{
    reloadScoreboard();
    sf::Texture bgTexture("img/bg.png");
    sf::Sprite bg(bgTexture);
    sf::RenderWindow window(sf::VideoMode({ 1200,800 }), "Saper", sf::Style::Close | sf::Style::Titlebar);

    sf::Font font("Arial.ttf");

    sf::Texture textures[12];
    std::string textureFiles[] = {
        "img/kafelek.png", "img/0.png", "img/1.png", "img/2.png", "img/3.png", "img/4.png",
        "img/5.png", "img/6.png", "img/7.png", "img/8.png", "img/Bomba.png", "img/flaga.png"
    };

    for (int i = 0; i < 12; ++i) {
        if (!textures[i].loadFromFile(textureFiles[i])) {
            std::cerr << "Nie mozna wczytac pliku: " << textureFiles[i] << std::endl;
            return -1;
        }
    }


    //Menu
    sf::Text title(font);
    title.setString("SAPER");
    title.setCharacterSize(75);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold);
    title.setPosition(sf::Vector2f(471.0f, 50.0f));
    title.setOutlineColor(sf::Color(0, 0, 0));
    title.setOutlineThickness(3);
    sf::Text option1Text(font);
    option1Text.setString("1.Poczatkujacy - 8x8, 10min");
    option1Text.setCharacterSize(32);
    option1Text.setFillColor(sf::Color::White);
    option1Text.setPosition(sf::Vector2f(401.0f, 200.0f));
    option1Text.setOutlineColor(sf::Color(0, 0, 0));
    option1Text.setOutlineThickness(3);
    sf::Text option2Text(font);
    option2Text.setString("2.Zaawansowany - 16x16, 40 min");
    option2Text.setCharacterSize(32);
    option2Text.setFillColor(sf::Color::White);
    option2Text.setPosition(sf::Vector2f(401.0f, 250.0f));
    option2Text.setOutlineColor(sf::Color(0, 0, 0));
    option2Text.setOutlineThickness(3);
    sf::Text option3Text(font);
    option3Text.setString("3.Ekspert - 30x16, 99 min");
    option3Text.setCharacterSize(32);
    option3Text.setFillColor(sf::Color::White);
    option3Text.setPosition(sf::Vector2f(401.0f, 300.0f));
    option3Text.setOutlineColor(sf::Color(0, 0, 0));
    option3Text.setOutlineThickness(3);


    sf::Text scoreboard(font);
    scoreboard.setString(scoreboardData);
    scoreboard.setCharacterSize(32);
    scoreboard.setFillColor(sf::Color::White);
    scoreboard.setPosition(sf::Vector2f(401.0f, 400.0f));
    scoreboard.setOutlineColor(sf::Color(0, 0, 0));
    scoreboard.setOutlineThickness(3);


    float boardShiftx = 0.0f;
    float boardShifty = 0.0f;

    sf::RectangleShape timerBox(sf::Vector2f(200.0f, 50.0f));
    sf::RectangleShape mineBox(sf::Vector2f(200.0f, 50.0f));
    sf::RectangleShape resetButton(sf::Vector2f(200.0f, 50.0f));
    sf::RectangleShape menuButton(sf::Vector2f(200.0f, 50.0f));
    sf::Text resetButtonText(font);
    sf::Text menuButtonText(font);

    resetButton.setPosition(sf::Vector2f(500.0f, 50.0f));
    resetButton.setFillColor(sf::Color::Transparent);
    resetButton.setOutlineColor(sf::Color::White);
    resetButton.setOutlineThickness(2.0f);

    menuButton.setPosition(sf::Vector2f(900.0f, 700.0f));
    menuButton.setFillColor(sf::Color::Transparent);
    menuButton.setOutlineColor(sf::Color::White);
    menuButton.setOutlineThickness(2.0f);

    resetButtonText.setString("Reset");
    resetButtonText.setCharacterSize(32);
    resetButtonText.setFillColor(sf::Color::White);
    resetButtonText.setStyle(sf::Text::Bold);
    resetButtonText.setPosition(sf::Vector2f(555.0f, 55.0f));
    resetButtonText.setOutlineColor(sf::Color(0, 0, 0));
    resetButtonText.setOutlineThickness(3);

    menuButtonText.setString("Menu");
    menuButtonText.setCharacterSize(32);
    menuButtonText.setFillColor(sf::Color::White);
    menuButtonText.setStyle(sf::Text::Bold);
    menuButtonText.setPosition(sf::Vector2f(950.0f, 705.0f));
    menuButtonText.setOutlineColor(sf::Color(0, 0, 0));
    menuButtonText.setOutlineThickness(3);

    mineBox.setPosition(sf::Vector2f(150.0f, 50.0f));
    mineBox.setFillColor(sf::Color::Transparent);
    mineBox.setOutlineColor(sf::Color::White);
    mineBox.setOutlineThickness(2.0f);

    timerBox.setPosition(sf::Vector2f(850.0f, 50.0f));
    timerBox.setFillColor(sf::Color::Transparent);
    timerBox.setOutlineColor(sf::Color::White);
    timerBox.setOutlineThickness(2.0f);

    sf::Text minesCounter(font);
    minesCounter.setCharacterSize(30);
    minesCounter.setFillColor(sf::Color::White);
    minesCounter.setPosition(sf::Vector2f(155.0f, 55.0f));
    minesCounter.setOutlineColor(sf::Color(0, 0, 0));
    minesCounter.setOutlineThickness(3);

    Scene currentScene = Scene::Menu;
    GameBoard* gameBoard = nullptr;

    int boardWidth = 8;
    int boardHeight = 8;

    bool rightClicked = false;
    bool leftClicked = false;
    bool gameStarted = false;
    bool gameOver = false;
    sf::Clock clock;

    while (window.isOpen())
    {

        while (const std::optional event = window.pollEvent())
        {

            if (event->is<sf::Event::Closed>())
                window.close();


            if (currentScene == Scene::Menu) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (option1Text.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                        gameBoard = new GameBoard(8, 8, 10);
                        currentScene = Scene::Game;
                        leftClicked = true;
                    }
                }
            }
            if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                leftClicked = false;  
            }
            if (currentScene == Scene::Menu) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (option2Text.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                        gameBoard = new GameBoard(16, 16, 40);
                        currentScene = Scene::Game;
                        leftClicked = true;
                    }
                }
            }

            if (currentScene == Scene::Menu) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (option3Text.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                        gameBoard = new GameBoard(30, 16, 99);
                        currentScene = Scene::Game;
                        leftClicked = true;
                    }
                }
            }

            if (currentScene == Scene::Game) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (menuButton.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                        currentScene = Scene::Menu;
                        delete gameBoard;
                        gameBoard = nullptr;
                        gameStarted = false;
                        reloadScoreboard();
                        scoreboard.setString(scoreboardData);
                        leftClicked = true;
                    }
                }
            }


            if (currentScene == Scene::Game && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !leftClicked && !gameBoard->gameOver) {
                sf::Vector2i position = sf::Mouse::getPosition(window);
                if (!gameStarted) {
                    clock.restart();  
                    gameStarted = true;
                }

                int x = (position.x - boardShiftx) / 30.0f;
                int y = (position.y - boardShifty) / 30.0f;
                if (gameBoard) {
                    gameBoard->reveal(x, y);
                }
                leftClicked = true;
            }

            if (currentScene == Scene::Game && sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && !rightClicked && !gameBoard->gameOver) {
                sf::Vector2i position = sf::Mouse::getPosition(window);

                int x = (position.x - boardShiftx) / 30.0f;
                int y = (position.y - boardShifty) / 30.0f;
                if (gameBoard) {
                    gameBoard->toggleFlag(x, y);
                }
                rightClicked = true;

            }
            if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
                rightClicked = false;  
            }
            if (currentScene == Scene::Game) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (resetButton.getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                        if (gameBoard) {
                            gameBoard->reset();
                        };
                        gameStarted = false;
                    }
                }
            }


        }

        window.clear();
        window.draw(bg);
        if (currentScene == Scene::Menu) {
            reloadScoreboard();
            // Wyświetlanie menu
            window.draw(title);
            window.draw(title);
            window.draw(option1Text);
            window.draw(option2Text);
            window.draw(option3Text);
            window.draw(scoreboard);
        }
        else if (currentScene == Scene::Game) {
            auto& board = gameBoard->getBoard();
            for (int y = 0; y < board.size(); ++y) {
                for (int x = 0; x < board[0].size(); ++x) {
                    sf::Sprite cell(textures[1]);

                    if (gameBoard) {
                        minesCounter.setString("Miny: " + std::to_string(gameBoard->getRemainingMines()));
                    }

                    if (board[y][x].isRevealed) {
                        if (board[y][x].isMine) {
                            cell.setTexture(textures[10]);
                            if (gameBoard) {
                                gameBoard->revealAllBombs();
                            }
                            gameOver = true;
                        }
                        else {
                            cell.setTexture(textures[board[y][x].neighboringMines + 1]);
                        }
                    }
                    else {
                        cell.setTexture(board[y][x].isFlagged ? textures[11] : textures[0]);
                    }
                    if (board[0].size() == 8) {
                        boardShiftx = 480.0f;
                        boardShifty = 250.0f;
                        cell.setPosition(sf::Vector2f(480.0f + x * 30.0f, 250.0f + y * 30.0f));
                    }
                    else if (board[0].size() == 16) {
                        boardShiftx = 350.0f;
                        boardShifty = 150.0f;
                        cell.setPosition(sf::Vector2f(350.0f + x * 30.0f, 150.0f + y * 30.0f));
                    }
                    else if (board[0].size() == 30) {
                        boardShiftx = 150.0f;
                        boardShifty = 150.0f;
                        cell.setPosition(sf::Vector2f(150.0f + x * 30.0f, 150.0f + y * 30.0f));
                    }
                    cell.setScale(sf::Vector2f(1.0f, 1.0f));
                    window.draw(cell);
                    window.draw(resetButton);
                    window.draw(resetButtonText);
                    window.draw(minesCounter);
                    window.draw(mineBox);
                    window.draw(timerBox);
                    window.draw(menuButton);
                    window.draw(menuButtonText);

                    //Inicjacja timera
                    float elapsedTime = gameStarted ? clock.getElapsedTime().asSeconds() : 0;

                    static float finalTime = 0.0f;

                    // Aktualizacja timera
                    if (gameStarted) {
                        elapsedTime = clock.getElapsedTime().asSeconds();
                    }

                    // Zatrzymywanie timera
                    if (gameBoard->gameOver && gameStarted) {
                        finalTime = elapsedTime;
                        gameStarted = false;
                    }
                    float displayTime = gameBoard->gameOver ? finalTime : elapsedTime;

                    sf::Text timerText(font);
                    timerText.setFont(font);
                    timerText.setCharacterSize(32);
                    timerText.setFillColor(sf::Color::White);
                    timerText.setString("Czas: " + std::to_string(static_cast<int>(displayTime)));
                    timerText.setPosition(sf::Vector2f(855.0f, 55.0f));
                    timerText.setOutlineColor(sf::Color(0, 0, 0));
                    timerText.setOutlineThickness(3);

                    window.draw(timerText);
                    if (gameBoard->gameOver) {
                        gameStarted = false;
                    }

                    if (gameBoard->isWin && gameBoard->writeTrue) {
                        if (board[0].size() == 8) {
                            const std::string newLine = "Poczatkujacy, " + std::to_string(static_cast<int>(finalTime)) + " sekund";
                            prependToFile("scoreboard.txt", newLine);
                        }
                        else if (board[0].size() == 16) {
                            const std::string newLine = "Zaawansowany, " + std::to_string(static_cast<int>(finalTime)) + " sekund";
                            prependToFile("scoreboard.txt", newLine);
                        }
                        else if (board[0].size() == 30) {
                            const std::string newLine = "Ekspert, " + std::to_string(static_cast<int>(finalTime)) + " sekund";
                            prependToFile("scoreboard.txt", newLine);
                        }
                        reloadScoreboard();
                        gameBoard->writeTrue = false;
                    }

                }
            }
        }
        window.display();
    }

}