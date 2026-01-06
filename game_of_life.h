#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

#include <vector>
#include <cstddef>

class GameOfLife {
public:
    GameOfLife(size_t width, size_t height);
    
    // Установить начальное состояние
    void setCell(size_t x, size_t y, bool alive);
    bool getCell(size_t x, size_t y) const;
    
    // Выполнить один шаг эволюции
    void step();
    
    // Очистить поле
    void clear();
    
    // Получить размеры поля
    size_t getWidth() const { return width_; }
    size_t getHeight() const { return height_; }
    
    // Вывести поле в консоль
    void print() const;
    
    // Установить случайное начальное состояние
    void randomize(double probability = 0.3);
    
    // Получить константную ссылку на сетку (для графического рендеринга)
    const std::vector<std::vector<bool>>& getGrid() const { return grid_; }

private:
    size_t width_;
    size_t height_;
    std::vector<std::vector<bool>> grid_;
    std::vector<std::vector<bool>> nextGrid_;
    
    // Подсчитать количество живых соседей
    int countNeighbors(size_t x, size_t y) const;
    
    // Проверить валидность координат
    bool isValid(size_t x, size_t y) const;
};

#endif // GAME_OF_LIFE_H

