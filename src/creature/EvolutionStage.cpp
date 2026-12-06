#include "EvolutionStage.hpp"

std::string toString(EvolutionStage stage) {
    switch (stage) {
        case EvolutionStage::BABY:  return "Bébé";
        case EvolutionStage::ADULT: return "Adulte";
    }
    return "";
}