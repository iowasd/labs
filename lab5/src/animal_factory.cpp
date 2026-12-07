#include "../include/animal_factory.h"

#include "../include/prey.h"

unique_ptr<Animal> AnimalFactory::CreatePrey(int startX, int startY, int startDirection,
                                             int period) {
    return make_unique<Rabbit>(startX, startY, startDirection, period);
}

unique_ptr<Animal> AnimalFactory::CreatePredator(Subspecies kind, int startX, int startY,
                                                 int startDirection, int period) {
    if (kind == Subspecies::Fox) {
        return make_unique<Fox>(startX, startY, startDirection, period);
    }
    return make_unique<Wolf>(startX, startY, startDirection, period);
}
