#pragma once

#include <memory>
#include <string>

using namespace std;

// Направления движения по часовой стрелке: 0 - вверх, 1 - вправо, 2 - вниз, 3 - влево
const int DIRECTION_COUNT = 4;


class Animal {
public:
    Animal(int startX, int startY, int startDirection, int period);
    virtual ~Animal() = default;
    Animal(const Animal&) = delete;
    Animal& operator=(const Animal&) = delete;

    // Этап "Движение": сдвиг на свою скорость с периодическими границами и поворот раз в k ходов
    virtual void Move(int width, int height) = 0;
    // Этап "Старение"
    virtual void Grow() = 0;
    // Этап "Размножение": детёныш или nullptr, если зверь в этот ход не размножается
    virtual unique_ptr<Animal> Reproduce() = 0;
    // Этап "Вымирание": достиг ли зверь максимального срока жизни
    virtual bool IsTooOld() const = 0;
    virtual bool IsPredator() const = 0;
    // Название вида для визуализации и отладки
    virtual string Name() const = 0;

    int X() const;
    int Y() const;
    int Direction() const;
    int TurnPeriod() const;
    int Age() const;
    int Eaten() const;
    bool IsAlive() const;
    void Kill();
    // Хищник съел count жертв
    void Feed(int count);

protected:
    // Общая часть движения для всех видов: steps клеток вперёд, затем поворот раз в k ходов
    void Step(int steps, int width, int height);
    void AddAge();
    void UseFood(int count);

private:
    int x;
    int y;
    int direction;
    int turnPeriod;
    int moves; // сколько ходов зверь уже сделал (для поворота раз в k ходов)
    int age;
    int eaten; // сытость: сколько жертв съедено и ещё не потрачено на размножение
    bool alive;
};
