#pragma once

#include "animal.h"

// "Жертва": двигается на 1 клетку, размножается в возрасте 5 и 10
class Prey : public Animal {
public:
    static const int SPEED = 1;
    static const int MAX_AGE = 10;
    static const int FIRST_BIRTH_AGE = 5;
    static const int SECOND_BIRTH_AGE = 10;

    Prey(int startX, int startY, int startDirection, int period);

    void Move(int width, int height) override;
    void Grow() override;
    unique_ptr<Animal> Reproduce() override;
    bool IsTooOld() const override;
    bool IsPredator() const override;

protected:
    // Детёныш того же вида, что и родитель (у кролика - кролик)
    virtual unique_ptr<Animal> MakeChild() const = 0;
};

// Конкретный вид жертвы
class Rabbit : public Prey {
public:
    Rabbit(int startX, int startY, int startDirection, int period);
    string Name() const override;

protected:
    unique_ptr<Animal> MakeChild() const override;
};
