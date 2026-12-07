#include "../include/animal.h"

Animal::Animal(int startX, int startY, int startDirection, int period)
    : x(startX), y(startY), direction(startDirection), turnPeriod(period), moves(0), age(0),
      eaten(0), alive(true) {
}

int Animal::X() const {
    return x;
}

int Animal::Y() const {
    return y;
}

int Animal::Direction() const {
    return direction;
}

int Animal::TurnPeriod() const {
    return turnPeriod;
}

int Animal::Age() const {
    return age;
}

int Animal::Eaten() const {
    return eaten;
}

bool Animal::IsAlive() const {
    return alive;
}

void Animal::Kill() {
    alive = false;
}

void Animal::Feed(int count) {
    eaten += count;
}


void Animal::Step(int steps, int width, int height) {
    const int dx[DIRECTION_COUNT] = {0, 1, 0, -1};
    const int dy[DIRECTION_COUNT] = {-1, 0, 1, 0};
    x = (((x + (dx[direction] * steps)) % width) + width) % width;
    y = (((y + (dy[direction] * steps)) % height) + height) % height;
    moves++;
    // раз в k ходов поворот по часовой стрелке после передвижения
    if (moves % turnPeriod == 0) {
        direction = (direction + 1) % DIRECTION_COUNT;
    }
}

void Animal::AddAge() {
    age++;
}

void Animal::UseFood(int count) {
    eaten -= count;
}
