#pragma once

#include <memory>

#include "animal.h"
#include "predator.h"

// Фабрика зверей создаёт объект нужного класса по описанию из входного файла
class AnimalFactory {
public:
    static unique_ptr<Animal> CreatePrey(int startX, int startY, int startDirection, int period);
    static unique_ptr<Animal> CreatePredator(Subspecies kind, int startX, int startY,
                                             int startDirection, int period);
};
