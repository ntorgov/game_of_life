#include "game_of_life.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <random>
#include <vector>
#include <functional>

// Примеры известных паттернов
void setupGlider(GameOfLife& game, size_t x, size_t y) {
    game.setCell(x + 1, y, true);
    game.setCell(x + 2, y + 1, true);
    game.setCell(x, y + 2, true);
    game.setCell(x + 1, y + 2, true);
    game.setCell(x + 2, y + 2, true);
}

void setupBlinker(GameOfLife& game, size_t x, size_t y) {
    game.setCell(x, y, true);
    game.setCell(x + 1, y, true);
    game.setCell(x + 2, y, true);
}

void setupBlock(GameOfLife& game, size_t x, size_t y) {
    game.setCell(x, y, true);
    game.setCell(x + 1, y, true);
    game.setCell(x, y + 1, true);
    game.setCell(x + 1, y + 1, true);
}

// Пушка глайдеров (Gosper Glider Gun) - создает глайдеры каждые 30 поколений
void setupGliderGun(GameOfLife& game, size_t x, size_t y) {
    // Левая часть
    game.setCell(x + 24, y, true);
    game.setCell(x + 22, y + 1, true);
    game.setCell(x + 24, y + 1, true);
    game.setCell(x + 12, y + 2, true);
    game.setCell(x + 13, y + 2, true);
    game.setCell(x + 20, y + 2, true);
    game.setCell(x + 21, y + 2, true);
    game.setCell(x + 34, y + 2, true);
    game.setCell(x + 35, y + 2, true);
    game.setCell(x + 11, y + 3, true);
    game.setCell(x + 15, y + 3, true);
    game.setCell(x + 20, y + 3, true);
    game.setCell(x + 21, y + 3, true);
    game.setCell(x + 34, y + 3, true);
    game.setCell(x + 35, y + 3, true);
    game.setCell(x, y + 4, true);
    game.setCell(x + 1, y + 4, true);
    game.setCell(x + 10, y + 4, true);
    game.setCell(x + 16, y + 4, true);
    game.setCell(x + 20, y + 4, true);
    game.setCell(x + 21, y + 4, true);
    game.setCell(x, y + 5, true);
    game.setCell(x + 1, y + 5, true);
    game.setCell(x + 10, y + 5, true);
    game.setCell(x + 14, y + 5, true);
    game.setCell(x + 16, y + 5, true);
    game.setCell(x + 17, y + 5, true);
    game.setCell(x + 22, y + 5, true);
    game.setCell(x + 24, y + 5, true);
    game.setCell(x + 10, y + 6, true);
    game.setCell(x + 16, y + 6, true);
    game.setCell(x + 24, y + 6, true);
    game.setCell(x + 11, y + 7, true);
    game.setCell(x + 15, y + 7, true);
    game.setCell(x + 12, y + 8, true);
    game.setCell(x + 13, y + 8, true);
}

// Паровоз (Lightweight Spaceship, LWSS) - движется по диагонали
void setupLightweightSpaceship(GameOfLife& game, size_t x, size_t y) {
    game.setCell(x + 1, y, true);
    game.setCell(x + 4, y, true);
    game.setCell(x, y + 1, true);
    game.setCell(x, y + 2, true);
    game.setCell(x + 4, y + 2, true);
    game.setCell(x, y + 3, true);
    game.setCell(x + 1, y + 3, true);
    game.setCell(x + 2, y + 3, true);
    game.setCell(x + 3, y + 3, true);
}

// Разместить случайные паттерны в случайных местах
void setupRandomPatterns(GameOfLife& game, size_t count = 20) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> xDist(0, game.getWidth() - 10);
    std::uniform_int_distribution<size_t> yDist(0, game.getHeight() - 10);
    std::uniform_int_distribution<int> patternDist(0, 3);
    
    // Максимальные размеры паттернов для проверки границ
    const size_t MAX_PATTERN_WIDTH = 5;
    const size_t MAX_PATTERN_HEIGHT = 5;
    
    // Вектор функций для размещения паттернов
    std::vector<std::function<void(GameOfLife&, size_t, size_t)>> patterns = {
        setupGlider,
        setupBlinker,
        setupBlock,
        setupLightweightSpaceship
    };
    
    for (size_t i = 0; i < count; ++i) {
        size_t x = xDist(gen);
        size_t y = yDist(gen);
        
        // Убедиться, что паттерн поместится на поле
        if (x + MAX_PATTERN_WIDTH < game.getWidth() && 
            y + MAX_PATTERN_HEIGHT < game.getHeight()) {
            int patternType = patternDist(gen);
            patterns[patternType](game, x, y);
        }
    }
}

int main() {
    const size_t WIDTH = 150;
    const size_t HEIGHT = 40;
    const int DELAY_MS = 10; // Задержка между шагами в миллисекундах
    
    GameOfLife game(WIDTH, HEIGHT);
    
    std::cout << "Игра 'Жизнь' (Conway's Game of Life)\n";
    std::cout << "Выберите режим:\n";
    std::cout << "1. Случайное начальное состояние\n";
    std::cout << "2. Планер (Glider)\n";
    std::cout << "3. Мигалка (Blinker)\n";
    std::cout << "4. Блок (Block)\n";
    std::cout << "5. Комбинация паттернов\n";
    std::cout << "6. Пушка глайдеров (Glider Gun)\n";
    std::cout << "7. Паровоз (Lightweight Spaceship)\n";
    std::cout << "8. Случайные паттерны в случайных местах\n";
    std::cout << "Введите номер (1-8): ";
    
    int choice;
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            game.randomize(0.3);
            break;
        case 2:
            setupGlider(game, 5, 5);
            break;
        case 3:
            setupBlinker(game, 10, 10);
            break;
        case 4:
            setupBlock(game, 20, 10);
            break;
        case 5:
            setupGlider(game, 5, 5);
            setupBlinker(game, 20, 5);
            setupBlock(game, 35, 10);
            setupGlider(game, 10, 15);
            break;
        case 6:
            setupGliderGun(game, 5, 8);
            break;
        case 7:
            setupLightweightSpaceship(game, 60, 10);
            break;
        case 8:
            setupRandomPatterns(game, 30);
            break;
        default:
            std::cout << "Неверный выбор, используется случайное состояние\n";
            game.randomize(0.3);
            break;
    }
    
    std::cout << "\nНажмите Ctrl+C для выхода\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    
    int generation = 0;
    while (true) {
        game.print();
        std::cout << "Поколение: " << generation++ << "\n";
        std::cout << "Нажмите Ctrl+C для выхода\n";
        
        game.step();
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
    }
    
    return 0;
}

