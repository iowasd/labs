#include "../include/world.h"

#include <algorithm>

#include "../include/predator.h"

World::World(int fieldWidth, int fieldHeight, unsigned seed)
    : width(fieldWidth), height(fieldHeight), random(seed), observer(nullptr) {
}

void World::AddAnimal(unique_ptr<Animal> animal) {
    animals.push_back(std::move(animal));
}

void World::SetObserver(WorldObserver* newObserver) {
    observer = newObserver;
}

int World::Width() const {
    return width;
}

int World::Height() const {
    return height;
}

const vector<unique_ptr<Animal>>& World::Animals() const {
    return animals;
}

int World::CountPrey() const {
    return static_cast<int>(count_if(animals.begin(), animals.end(),
                                     [](const unique_ptr<Animal>& a) { return !a->IsPredator(); }));
}

int World::CountPredators() const {
    return static_cast<int>(animals.size()) - CountPrey();
}

int World::CellIndex(const Animal& animal) const {
    return (animal.Y() * width) + animal.X();
}

void World::Run(int turns) {
    Notify(0, "начальное состояние");
    for (int t = 1; t <= turns; t++) {
        Turn(t);
    }
}

void World::Turn(int turnNumber) {
    MovePhase();
    Notify(turnNumber, "движение");
    FeedPhase();
    Notify(turnNumber, "питание");
    AgePhase();
    Notify(turnNumber, "старение");
    ReproducePhase();
    Notify(turnNumber, "размножение");
    DiePhase();
    Notify(turnNumber, "вымирание");
}

// Полиморфный вызов: каждый зверь двигается со своей скоростью
void World::MovePhase() {
    for (auto& animal : animals) {
        animal->Move(width, height);
    }
}

// Хищники разных подвидов в одной клетке убивают друг друга с вероятностью 50 %,
// при этом не насыщаются (дополнительное задание 3)
void World::Fight(const vector<Predator*>& predators) {
    bernoulli_distribution coin(0.5);
    for (Predator* hunter : predators) {
        for (Predator* victim : predators) {
            if (hunter->IsAlive() && victim->IsAlive() && hunter->Kind() != victim->Kind() &&
                coin(random)) {
                victim->Kill();
            }
        }
    }
}

// Первый живой хищник в клетке съедает всех жертв этой клетки
void World::Hunt(const vector<Predator*>& predators, const vector<Animal*>& prey) {
    if (prey.empty()) {
        return;
    }
    for (Predator* hunter : predators) {
        if (hunter->IsAlive()) {
            for (Animal* victim : prey) {
                victim->Kill();
            }
            hunter->Feed(static_cast<int>(prey.size()));
            return;
        }
    }
}

// Питание: звери раскладываются по клеткам, в каждой клетке сначала драка подвидов, затем охота
void World::FeedPhase() {
    vector<vector<Predator*>> predators(static_cast<size_t>(width) * height);
    vector<vector<Animal*>> prey(static_cast<size_t>(width) * height);
    for (auto& animal : animals) {
        const int cell = CellIndex(*animal);
        if (animal->IsPredator()) {
            predators[cell].push_back(dynamic_cast<Predator*>(animal.get()));
        } else {
            prey[cell].push_back(animal.get());
        }
    }
    for (size_t cell = 0; cell < prey.size(); cell++) {
        Fight(predators[cell]);
        Hunt(predators[cell], prey[cell]);
    }
    RemoveDead();
}

void World::AgePhase() {
    for (auto& animal : animals) {
        animal->Grow();
    }
}

// Детёныши добавляются в конец массива и в этот ход уже не размножаются
void World::ReproducePhase() {
    const size_t parents = animals.size();
    for (size_t i = 0; i < parents; i++) {
        unique_ptr<Animal> child = animals[i]->Reproduce();
        if (child) {
            animals.push_back(std::move(child));
        }
    }
}

void World::DiePhase() {
    for (auto& animal : animals) {
        if (animal->IsTooOld()) {
            animal->Kill();
        }
    }
    RemoveDead();
}

void World::RemoveDead() {
    animals.erase(remove_if(animals.begin(), animals.end(),
                            [](const unique_ptr<Animal>& a) { return !a->IsAlive(); }),
                  animals.end());
}

void World::Notify(int turnNumber, const string& stage) {
    if (observer != nullptr) {
        observer->OnStage(*this, turnNumber, stage);
    }
}

vector<string> World::Render() const {
    vector<int> prey(static_cast<size_t>(width) * height, 0);
    vector<int> predators(static_cast<size_t>(width) * height, 0);
    for (const auto& animal : animals) {
        if (animal->IsPredator()) {
            predators[CellIndex(*animal)]++;
        } else {
            prey[CellIndex(*animal)]++;
        }
    }
    vector<string> rows;
    for (int y = 0; y < height; y++) {
        string row;
        for (int x = 0; x < width; x++) {
            const int i = (y * width) + x;
            if (predators[i] > 0) {
                row += "-" + to_string(predators[i]);
            } else if (prey[i] > 0) {
                row += "+" + to_string(prey[i]);
            } else {
                row += '*';
            }
        }
        rows.push_back(row);
    }
    return rows;
}
