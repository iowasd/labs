#include "../include/predator.h"

Predator::Predator(int startX, int startY, int startDirection, int period)
    : Animal(startX, startY, startDirection, period) {
}

void Predator::Move(int width, int height) {
    Step(SPEED, width, height);
}

void Predator::Grow() {
    AddAge();
}

// Хищник, съевший 2 жертвы, порождает ещё одного хищника; съеденные жертвы "тратятся"
unique_ptr<Animal> Predator::Reproduce() {
    if (Eaten() >= FOOD_FOR_BIRTH) {
        UseFood(FOOD_FOR_BIRTH);
        return MakeChild();
    }
    return nullptr;
}

bool Predator::IsTooOld() const {
    return Age() >= MAX_AGE;
}

bool Predator::IsPredator() const {
    return true;
}

Wolf::Wolf(int startX, int startY, int startDirection, int period)
    : Predator(startX, startY, startDirection, period) {
}

string Wolf::Name() const {
    return "волк";
}

Subspecies Wolf::Kind() const {
    return Subspecies::Wolf;
}

unique_ptr<Animal> Wolf::MakeChild() const {
    return make_unique<Wolf>(X(), Y(), Direction(), TurnPeriod());
}

Fox::Fox(int startX, int startY, int startDirection, int period)
    : Predator(startX, startY, startDirection, period) {
}

string Fox::Name() const {
    return "лиса";
}

Subspecies Fox::Kind() const {
    return Subspecies::Fox;
}

unique_ptr<Animal> Fox::MakeChild() const {
    return make_unique<Fox>(X(), Y(), Direction(), TurnPeriod());
}
