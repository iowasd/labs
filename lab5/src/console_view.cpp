#include "../include/console_view.h"

#include <chrono>
#include <thread>
#include <vector>

#include "../include/predator.h"

namespace {

const int CELL_WIDTH = 5;

// Ячейка шириной 5 символов, выровненная по правому краю
string Pad(const string& text) {
    if (static_cast<int>(text.size()) >= CELL_WIDTH) {
        return text;
    }
    return string(CELL_WIDTH - text.size(), ' ') + text;
}

// Число зверей каждого вида в каждой клетке поля
struct CellCounts {
    vector<int> prey;
    vector<int> wolves;
    vector<int> foxes;
    int wolfTotal = 0;
    int foxTotal = 0;
};

CellCounts CountAnimals(const World& world) {
    const size_t cells = static_cast<size_t>(world.Width()) * world.Height();
    CellCounts counts{vector<int>(cells, 0), vector<int>(cells, 0), vector<int>(cells, 0)};
    for (const auto& animal : world.Animals()) {
        const int i = (animal->Y() * world.Width()) + animal->X();
        if (!animal->IsPredator()) {
            counts.prey[i]++;
        } else if (dynamic_cast<const Predator&>(*animal).Kind() == Subspecies::Fox) {
            counts.foxes[i]++;
            counts.foxTotal++;
        } else {
            counts.wolves[i]++;
            counts.wolfTotal++;
        }
    }
    return counts;
}

// Текст клетки: "." - пусто, "+k" - k жертв,
// "Wk" / "Fk" - k волков / лис, "-k" - k хищников обоих подвидов
string CellText(const CellCounts& counts, int i) {
    const int predators = counts.wolves[i] + counts.foxes[i];
    if (predators > 0) {
        char mark = '-';
        if (counts.foxes[i] == 0) {
            mark = 'W';
        } else if (counts.wolves[i] == 0) {
            mark = 'F';
        }
        string text = string(1, mark) + to_string(predators);
        // после движения хищник и жертвы могут оказаться в одной клетке (до питания)
        if (counts.prey[i] > 0) {
            text += "+" + to_string(counts.prey[i]);
        }
        return Pad(text);
    }
    if (counts.prey[i] > 0) {
        return Pad("+" + to_string(counts.prey[i]));
    }
    return "    .";
}

} // namespace

ConsoleView::ConsoleView(ostream& stream, int delay) : out(stream), delayMs(delay) {
}

void ConsoleView::OnStage(const World& world, int turnNumber, const string& stage) {
    const CellCounts counts = CountAnimals(world);
    const string border = "+" + string(static_cast<size_t>(world.Width()) * CELL_WIDTH, '-') + "+";
    out << "Ход " << turnNumber << ", этап: " << stage << '\n' << border << '\n';
    for (int y = 0; y < world.Height(); y++) {
        out << '|';
        for (int x = 0; x < world.Width(); x++) {
            out << CellText(counts, (y * world.Width()) + x);
        }
        out << "|\n";
    }
    out << border << '\n';
    out << "жертв: " << world.CountPrey() << ", волков: " << counts.wolfTotal
        << ", лис: " << counts.foxTotal << "\n\n";
    out.flush();
    if (delayMs > 0) {
        this_thread::sleep_for(chrono::milliseconds(delayMs));
    }
}