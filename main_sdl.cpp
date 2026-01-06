#include "game_of_life.h"
#include <SDL.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <random>
#include <vector>
#include <functional>
#include <string>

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
    
    const size_t MAX_PATTERN_WIDTH = 5;
    const size_t MAX_PATTERN_HEIGHT = 5;
    
    std::vector<std::function<void(GameOfLife&, size_t, size_t)>> patterns = {
        setupGlider,
        setupBlinker,
        setupBlock,
        setupLightweightSpaceship
    };
    
    for (size_t i = 0; i < count; ++i) {
        size_t x = xDist(gen);
        size_t y = yDist(gen);
        
        if (x + MAX_PATTERN_WIDTH < game.getWidth() && 
            y + MAX_PATTERN_HEIGHT < game.getHeight()) {
            int patternType = patternDist(gen);
            patterns[patternType](game, x, y);
        }
    }
}

// Рендеринг игры в SDL2
void renderGame(SDL_Renderer* renderer, const GameOfLife& game, int cellSize) {
    // Очистить экран черным цветом
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    // Отрисовать живые клетки белым цветом
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    const auto& grid = game.getGrid();
    
    for (size_t y = 0; y < grid.size(); ++y) {
        for (size_t x = 0; x < grid[y].size(); ++x) {
            if (grid[y][x]) {
                SDL_Rect rect = {
                    static_cast<int>(x * cellSize),
                    static_cast<int>(y * cellSize),
                    cellSize,
                    cellSize
                };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
    
    SDL_RenderPresent(renderer);
}

int main(int /* argc */, char* /* argv */[]) {
    const size_t GAME_WIDTH = 800;
    const size_t GAME_HEIGHT = 600;
    const int CELL_SIZE = 1; // Размер одной клетки в пикселях
    const int WINDOW_WIDTH = GAME_WIDTH * CELL_SIZE;
    const int WINDOW_HEIGHT = GAME_HEIGHT * CELL_SIZE;
    const int DELAY_MS = 0; // Задержка между шагами в миллисекундах
    
    // Инициализация SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "Ошибка инициализации SDL: " << SDL_GetError() << std::endl;
        return 1;
    }
    
    // Создание окна
    SDL_Window* window = SDL_CreateWindow(
        "Conway's Game of Life",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!window) {
        std::cerr << "Ошибка создания окна: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    
    // Создание рендерера
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Ошибка создания рендерера: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    GameOfLife game(GAME_WIDTH, GAME_HEIGHT);
    
    std::cout << "Игра 'Жизнь' (Conway's Game of Life) - Графическая версия\n";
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
            setupGlider(game, 10, 10);
            break;
        case 3:
            setupBlinker(game, 50, 50);
            break;
        case 4:
            setupBlock(game, 80, 60);
            break;
        case 5:
            setupGlider(game, 10, 10);
            setupBlinker(game, 50, 20);
            setupBlock(game, 100, 60);
            setupGlider(game, 30, 80);
            break;
        case 6:
            setupGliderGun(game, 10, 60);
            break;
        case 7:
            setupLightweightSpaceship(game, 50, 50);
            break;
        case 8:
            setupRandomPatterns(game, 90);
            break;
        default:
            std::cout << "Неверный выбор, используется случайное состояние\n";
            game.randomize(0.3);
            break;
    }
    
    std::cout << "\nУправление:\n";
    std::cout << "- Пробел: пауза/продолжить\n";
    std::cout << "- R: сброс и случайное состояние\n";
    std::cout << "- ESC или закрыть окно: выход\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    
    bool running = true;
    bool paused = false;
    int generation = 0;
    SDL_Event event;
    
    while (running) {
        // Обработка событий
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                    case SDLK_SPACE:
                        paused = !paused;
                        break;
                    case SDLK_r:
                        game.clear();
                        game.randomize(0.3);
                        generation = 0;
                        break;
                }
            }
        }
        
        // Рендеринг
        renderGame(renderer, game, CELL_SIZE);
        
        // Обновление состояния (если не на паузе)
        if (!paused) {
            game.step();
            generation++;
            // Обновить заголовок окна с номером поколения
            std::string title = "Conway's Game of Life - Поколение: " + std::to_string(generation);
            SDL_SetWindowTitle(window, title.c_str());
        }
        
        // Задержка
        SDL_Delay(DELAY_MS);
    }
    
    // Очистка ресурсов
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}

