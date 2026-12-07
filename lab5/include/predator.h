#pragma once

#include <cstdint>

#include "animal.h"

// Подвиды хищников: хищники разных подвидов дерутся, оказавшись в одной клетке
enum class Subspecies : uint8_t { Wolf = 0, Fox = 1 };

// "Хищник": двигается на 2 клетки, съев 2 жертвы, порождает ещё одного хищника
class Predator : public Animal {
public:
    static const int SPEED = 2;
    static const int MAX_AGE = 20;
    static const int FOOD_FOR_BIRTH = 2;

    Predator(int startX, int startY, int startDirection, int period);

    void Move(int width, int height) override;
    void Grow() override;
    unique_ptr<Animal> Reproduce() override;
    bool IsTooOld() const override;
    bool IsPredator() const override;
    virtual Subspecies Kind() const = 0;

protected:
    virtual unique_ptr<Animal> MakeChild() const = 0;
};

class Wolf : public Predator {
public:
    Wolf(int startX, int startY, int startDirection, int period);
    string Name() const override;
    Subspecies Kind() const override;

protected:
    unique_ptr<Animal> MakeChild() const override;
};

class Fox : public Predator {
public:
    Fox(int startX, int startY, int startDirection, int period);
    string Name() const override;
    Subspecies Kind() const override;

protected:
    unique_ptr<Animal> MakeChild() const override;
};
