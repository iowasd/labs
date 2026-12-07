#pragma once

#include <memory>
#include <string>

#include "world.h"

// Задача из входного файла: поле со зверями и число ходов T
struct Task {
    unique_ptr<World> world;
    int turns = 0;
};

// Чтение входного файла: N M T, затем R W, затем R жертв и W хищников (x y d k).
// В строке хищника допускается пятое число - подвид (0 - волк, 1 - лиса)
Task LoadTask(const string& path, unsigned seed);

// Генерация случайных начальных данных в файл
void GenerateInput(const string& path, int width, int height, int turns, int preyCount,
                   int predatorCount, unsigned seed);

// Запись итогового поля в выходной файл
void SaveResult(const string& path, const World& world);
