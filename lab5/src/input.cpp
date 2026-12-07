#include "../include/input.h"

#include <fstream>
#include <random>
#include <sstream>
#include <stdexcept>

#include "../include/animal_factory.h"

namespace {

void CheckAnimal(int x, int y, int direction, int turnPeriod, const World& world,
                 const string& what) {
    if (x < 0 || x >= world.Width() || y < 0 || y >= world.Height()) {
        throw runtime_error(what + ": координаты вне поля");
    }
    if (direction < 0 || direction >= DIRECTION_COUNT) {
        throw runtime_error(what + ": направление должно быть от 0 до 3");
    }
    if (turnPeriod <= 0) {
        throw runtime_error(what + ": k должно быть больше нуля");
    }
}

} // namespace

Task LoadTask(const string& path, unsigned seed) {
    ifstream in(path);
    if (!in) {
        throw runtime_error("не удалось открыть входной файл " + path);
    }
    int width = 0;
    int height = 0;
    int turns = 0;
    int preyCount = 0;
    int predatorCount = 0;
    if (!(in >> width >> height >> turns >> preyCount >> predatorCount)) {
        throw runtime_error("ожидались числа N M T и R W");
    }
    if (width <= 0 || height <= 0 || turns < 0 || preyCount < 0 || predatorCount < 0) {
        throw runtime_error(
            "размеры поля должны быть положительными, остальные числа - неотрицательными");
    }
    Task task;
    task.turns = turns;
    task.world = make_unique<World>(width, height, seed);
    for (int i = 0; i < preyCount; i++) {
        int x = 0;
        int y = 0;
        int d = 0;
        int k = 0;
        const string what = "жертва " + to_string(i + 1);
        if (!(in >> x >> y >> d >> k)) {
            throw runtime_error(what + ": ожидались числа x y d k");
        }
        CheckAnimal(x, y, d, k, *task.world, what);
        task.world->AddAnimal(AnimalFactory::CreatePrey(x, y, d, k));
    }
    // строки хищников читаются целиком, так как пятое число (подвид) необязательное
    string line;
    getline(in, line);
    for (int i = 0; i < predatorCount; i++) {
        const string what = "хищник " + to_string(i + 1);
        // пустые строки между описаниями пропускаются
        line.clear();
        while (line.find_first_not_of(" \t\r") == string::npos) {
            if (!getline(in, line)) {
                throw runtime_error(what + ": ожидались числа x y d k");
            }
        }
        istringstream fields(line);
        int x = 0;
        int y = 0;
        int d = 0;
        int k = 0;
        int kind = 0;
        if (!(fields >> x >> y >> d >> k)) {
            throw runtime_error(what + ": ожидались числа x y d k");
        }
        if (!(fields >> kind)) {
            kind = 0;
        }
        CheckAnimal(x, y, d, k, *task.world, what);
        if (kind != 0 && kind != 1) {
            throw runtime_error(what + ": подвид должен быть 0 (волк) или 1 (лиса)");
        }
        task.world->AddAnimal(
            AnimalFactory::CreatePredator(static_cast<Subspecies>(kind), x, y, d, k));
    }
    return task;
}

void GenerateInput(const string& path, int width, int height, int turns, int preyCount,
                   int predatorCount, unsigned seed) {
    if (width <= 0 || height <= 0 || turns < 0 || preyCount < 0 || predatorCount < 0) {
        throw runtime_error("некорректные параметры генерации");
    }
    ofstream out(path);
    if (!out) {
        throw runtime_error("не удалось создать файл " + path);
    }
    mt19937 random(seed);
    uniform_int_distribution<int> randomX(0, width - 1);
    uniform_int_distribution<int> randomY(0, height - 1);
    uniform_int_distribution<int> randomDirection(0, DIRECTION_COUNT - 1);
    uniform_int_distribution<int> randomPeriod(1, 10);
    uniform_int_distribution<int> randomKind(0, 1);
    out << width << ' ' << height << ' ' << turns << '\n';
    out << preyCount << ' ' << predatorCount << '\n';
    for (int i = 0; i < preyCount; i++) {
        out << randomX(random) << ' ' << randomY(random) << ' ' << randomDirection(random) << ' '
            << randomPeriod(random) << '\n';
    }
    for (int i = 0; i < predatorCount; i++) {
        out << randomX(random) << ' ' << randomY(random) << ' ' << randomDirection(random) << ' '
            << randomPeriod(random) << ' ' << randomKind(random) << '\n';
    }
}

void SaveResult(const string& path, const World& world) {
    ofstream out(path);
    if (!out) {
        throw runtime_error("не удалось создать выходной файл " + path);
    }
    for (const string& row : world.Render()) {
        out << row << '\n';
    }
}
