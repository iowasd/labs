#include "../include/prey.h"

Prey::Prey(int startX, int startY, int startDirection, int period)
    : Animal(startX, startY, startDirection, period) {
}

void Prey::Move(int width, int height) {
    Step(SPEED, width, height);
}

void Prey::Grow() {
    AddAge();
}

// Жертва размножается дважды за жизнь: достигнув возраста 5 и 10
unique_ptr<Animal> Prey::Reproduce() {
    if (Age() == FIRST_BIRTH_AGE || Age() == SECOND_BIRTH_AGE) {
        return MakeChild();
    }
    return nullptr;
}

bool Prey::IsTooOld() const {
    return Age() >= MAX_AGE;
}

bool Prey::IsPredator() const {
    return false;
}

Rabbit::Rabbit(int startX, int startY, int startDirection, int period)
    : Prey(startX, startY, startDirection, period) {
}

string Rabbit::Name() const {
    return "кролик";
}

// Детёныш появляется в клетке родителя, с тем же направлением и тем же k, возраст 0
unique_ptr<Animal> Rabbit::MakeChild() const {
    return make_unique<Rabbit>(X(), Y(), Direction(), TurnPeriod());
}
