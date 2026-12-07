#pragma once

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "animal.h"

class WorldObserver;
class Predator;

// Поле с периодическими границами и все звери на нём.
// Звери хранятся в массиве указателей на базовый класс Animal
class World {
public:
    World(int fieldWidth, int fieldHeight, unsigned seed);

    void AddAnimal(unique_ptr<Animal> animal);
    // Подписать наблюдателя, которому сообщается о каждом завершённом этапе
    void SetObserver(WorldObserver* newObserver);

    // Один ход из пяти этапов
    void Turn(int turnNumber);
    void Run(int turns);

    int Width() const;
    int Height() const;
    const vector<unique_ptr<Animal>>& Animals() const;
    int CountPrey() const;
    int CountPredators() const;

    // Итоговое поле: height строк по width ячеек ("*", "+k" или "-k")
    vector<string> Render() const;

private:
    void MovePhase();
    void FeedPhase();
    void Fight(const vector<Predator*>& predators);
    void Hunt(const vector<Predator*>& predators, const vector<Animal*>& prey);
    void AgePhase();
    void ReproducePhase();
    void DiePhase();
    void RemoveDead();
    void Notify(int turnNumber, const string& stage);
    int CellIndex(const Animal& animal) const;

    int width;
    int height;
    vector<unique_ptr<Animal>> animals;
    mt19937 random;
    WorldObserver* observer;
};

// визуализация этапов подключается без изменения World
class WorldObserver {
public:
    WorldObserver() = default;
    virtual ~WorldObserver() = default;
    WorldObserver(const WorldObserver&) = delete;
    WorldObserver& operator=(const WorldObserver&) = delete;
    virtual void OnStage(const World& world, int turnNumber, const string& stage) = 0;
};
