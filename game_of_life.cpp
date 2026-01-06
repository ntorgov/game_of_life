#include "game_of_life.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <random>

GameOfLife::GameOfLife(size_t width, size_t height)
    : width_(width), height_(height) {
    grid_.resize(height_, std::vector<bool>(width_, false));
    nextGrid_.resize(height_, std::vector<bool>(width_, false));
}

void GameOfLife::setCell(size_t x, size_t y, bool alive) {
    if (isValid(x, y)) {
        grid_[y][x] = alive;
    }
}

bool GameOfLife::getCell(size_t x, size_t y) const {
    if (isValid(x, y)) {
        return grid_[y][x];
    }
    return false;
}

void GameOfLife::step() {
    // Вычислить следующее состояние
    for (size_t y = 0; y < height_; ++y) {
        for (size_t x = 0; x < width_; ++x) {
            int neighbors = countNeighbors(x, y);
            bool current = grid_[y][x];
            
            // Правила игры "Жизнь":
            // 1. Живая клетка с 2-3 соседями выживает
            // 2. Мертвая клетка с 3 соседями оживает
            // 3. Остальные умирают или остаются мертвыми
            if (current) {
                nextGrid_[y][x] = (neighbors == 2 || neighbors == 3);
            } else {
                nextGrid_[y][x] = (neighbors == 3);
            }
        }
    }
    
    // Обновить текущее состояние
    grid_ = nextGrid_;
}

void GameOfLife::clear() {
    for (size_t y = 0; y < height_; ++y) {
        for (size_t x = 0; x < width_; ++x) {
            grid_[y][x] = false;
        }
    }
}

void GameOfLife::print() const {
    // Очистить экран (ANSI escape code)
    std::cout << "\033[2J\033[H";
    
    // Вывести верхнюю границу
    std::cout << "+";
    for (size_t x = 0; x < width_; ++x) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    // Вывести поле
    for (size_t y = 0; y < height_; ++y) {
        std::cout << "|";
        for (size_t x = 0; x < width_; ++x) {
            std::cout << (grid_[y][x] ? "█" : " ");
        }
        std::cout << "|\n";
    }
    
    // Вывести нижнюю границу
    std::cout << "+";
    for (size_t x = 0; x < width_; ++x) {
        std::cout << "-";
    }
    std::cout << "+\n";
}

void GameOfLife::randomize(double probability) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    
    for (size_t y = 0; y < height_; ++y) {
        for (size_t x = 0; x < width_; ++x) {
            grid_[y][x] = dis(gen) < probability;
        }
    }
}

int GameOfLife::countNeighbors(size_t x, size_t y) const {
    int count = 0;
    
    // Проверить все 8 соседних клеток
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue; // Пропустить саму клетку
            
            size_t nx = x + dx;
            size_t ny = y + dy;
            
            if (isValid(nx, ny) && grid_[ny][nx]) {
                ++count;
            }
        }
    }
    
    return count;
}

bool GameOfLife::isValid(size_t x, size_t y) const {
    return x < width_ && y < height_;
}

