#ifndef CREATURESTATE_HPP
#define CREATURESTATE_HPP

#pragma once

#include <string>

enum class CreatureState
{
    HAPPY,
    FED,
    CLEAN,
    FIT,
    SAD,
    HUNGRY,
    DIRTY,
    SICK,
    DYING
};

inline std::string toString(CreatureState state)
{
    switch (state)
    {
        case CreatureState::HAPPY:  return "HAPPY";
        case CreatureState::FED:    return "FED";
        case CreatureState::CLEAN:  return "CLEAN";
        case CreatureState::FIT:    return "FIT";
        case CreatureState::SAD:    return "SAD";
        case CreatureState::HUNGRY: return "HUNGRY";
        case CreatureState::DIRTY:  return "DIRTY";
        case CreatureState::SICK:   return "SICK";
        case CreatureState::DYING:  return "DYING";
    }
    return "UNKNOWN";
}

#endif // CREATURESTATE_HPP