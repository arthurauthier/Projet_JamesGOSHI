#include "Creature.hpp"

namespace {
    // Taux de décroissance (points par seconde de jeu)
    constexpr float HUNGER_DECAY      = 2.0f;
    constexpr float CLEANLINESS_DECAY = 1.0f;
    constexpr float HAPPINESS_DECAY   = 1.5f;

    // Effet des actions (à ajuster en jouant)
    constexpr float FEED_AMOUNT       = 30.0f;
    constexpr float CLEAN_AMOUNT      = 40.0f;
    constexpr float PLAY_WIN_AMOUNT   = 30.0f;
    constexpr float PLAY_LOSE_AMOUNT  = 10.0f;

    // Moyenne minimale des besoins pour être "en forme"
    constexpr float FIT_AVERAGE       = 75.0f;
}

Creature::Creature(const std::string& name)
    : name_(name),
      hunger_("hunger", HUNGER_DECAY),
      cleanliness_("cleanliness", CLEANLINESS_DECAY),
      happiness_("happiness", HAPPINESS_DECAY)
{
}

void Creature::update(float dt) {
    const float scaled = dt * decayMultiplier();
    hunger_.decay(scaled);
    cleanliness_.decay(scaled);
    happiness_.decay(scaled);
}

void Creature::feed()  { hunger_.increase(FEED_AMOUNT); }
void Creature::clean() { cleanliness_.increase(CLEAN_AMOUNT); }

void Creature::play(bool won) {
    happiness_.increase(won ? PLAY_WIN_AMOUNT : PLAY_LOSE_AMOUNT);
}

Need& Creature::getNeed(NeedType type) {
    switch (type) {
        case NeedType::HUNGER:      return hunger_;
        case NeedType::CLEANLINESS: return cleanliness_;
        case NeedType::HAPPINESS:   return happiness_;
    }
    return hunger_;   // jamais atteint, évite l'avertissement du compilateur
}

const Need& Creature::getNeed(NeedType type) const {
    switch (type) {
        case NeedType::HUNGER:      return hunger_;
        case NeedType::CLEANLINESS: return cleanliness_;
        case NeedType::HAPPINESS:   return happiness_;
    }
    return hunger_;
}

std::set<CreatureState> Creature::getStates() const {
    std::set<CreatureState> states;

    // Un état positif ou négatif par besoin (jamais les deux)
    if (hunger_.isAlmostFull())           states.insert(CreatureState::FED);
    else if (hunger_.isAlmostEmpty())     states.insert(CreatureState::HUNGRY);

    if (cleanliness_.isAlmostFull())      states.insert(CreatureState::CLEAN);
    else if (cleanliness_.isAlmostEmpty()) states.insert(CreatureState::DIRTY);

    if (happiness_.isAlmostFull())        states.insert(CreatureState::HAPPY);
    else if (happiness_.isAlmostEmpty())  states.insert(CreatureState::SAD);

    const Need* needs[] = { &hunger_, &cleanliness_, &happiness_ };
    int emptyCount = 0;
    bool anyLow = false;
    for (const Need* n : needs) {
        if (n->isEmpty())       ++emptyCount;
        if (n->isAlmostEmpty()) anyLow = true;
    }

    if (!anyLow && averageNeeds() >= FIT_AVERAGE) states.insert(CreatureState::FIT);
    if (emptyCount >= 1)                          states.insert(CreatureState::SICK);
    if (emptyCount == 3)                          states.insert(CreatureState::DYING);

    return states;
}

bool Creature::hasState(CreatureState s) const {
    return getStates().count(s) > 0;
}

float Creature::averageNeeds() const {
    return (hunger_.getValue() + cleanliness_.getValue() + happiness_.getValue()) / 3.0f;
}

const std::string& Creature::getName() const {
    return name_;
}

void Creature::setName(const std::string& name) {
    name_ = name;
}

bool Creature::canEvolve() const {
    return false;
}

float Creature::decayMultiplier() const {
    return 1.0f;
}
