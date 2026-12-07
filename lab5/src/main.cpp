// Лабораторная работа №5, вариант 1: "Хищник - жертва"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../include/console_view.h"
#include "../include/input.h"

using namespace std;

namespace {

void PrintUsage(const char* program) {
    cout << "Использование:\n"
         << "  " << program << " <input> <output> [опции]\n\n"
         << "Опции:\n"
         << "  --visual показать поле после каждого этапа каждого хода\n"
         << "  --delay <мс> пауза между этапами при --visual\n"
         << "  --seed <число> зерно генератора случайных чисел (генерация и драки подвидов)\n"
         << "  --generate N M T R W сначала записать в <input> случайных зверей, затем "
            "моделировать\n";
}

int ToInt(const string& text) {
    size_t used = 0;
    const int value = stoi(text, &used);
    if (used != text.size()) {
        throw invalid_argument(text);
    }
    return value;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 3) {
        PrintUsage(argv[0]);
        return 1;
    }
    const string inputPath = argv[1];
    const string outputPath = argv[2];
    bool visual = false;
    int delayMs = 0;
    unsigned seed = 1;
    bool generate = false;
    int generated[5] = {0, 0, 0, 0, 0};
    try {
        for (int i = 3; i < argc; i++) {
            const string option = argv[i];
            if (option == "--visual") {
                visual = true;
            } else if (option == "--delay" && i + 1 < argc) {
                delayMs = ToInt(argv[++i]);
            } else if (option == "--seed" && i + 1 < argc) {
                seed = static_cast<unsigned>(ToInt(argv[++i]));
            } else if (option == "--generate" && i + 5 < argc) {
                generate = true;
                for (int& value : generated) {
                    value = ToInt(argv[++i]);
                }
            } else {
                PrintUsage(argv[0]);
                return 1;
            }
        }
        if (generate) {
            GenerateInput(inputPath, generated[0], generated[1], generated[2], generated[3],
                          generated[4], seed);
            cout << "Случайные начальные данные записаны в " << inputPath << '\n';
        }
        Task task = LoadTask(inputPath, seed);
        ConsoleView view(cout, delayMs);
        if (visual) {
            task.world->SetObserver(&view);
        }
        task.world->Run(task.turns);
        SaveResult(outputPath, *task.world);
        cout << "Результат после " << task.turns << " ходов записан в " << outputPath << ":\n";
        for (const string& row : task.world->Render()) {
            cout << row << '\n';
        }
    } catch (const invalid_argument&) {
        cerr << "Ошибка: в параметрах ожидалось число\n";
        return 1;
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
