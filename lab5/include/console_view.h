#pragma once

#include <ostream>

#include "world.h"


class ConsoleView : public WorldObserver {
public:
    ConsoleView(ostream& stream, int delay);
    void OnStage(const World& world, int turnNumber, const string& stage) override;

private:
    ostream& out;
    int delayMs;
};