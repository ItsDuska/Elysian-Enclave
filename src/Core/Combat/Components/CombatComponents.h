#pragma once
#include <SFML/System/Vector2.hpp>

namespace fight {

struct HealthComponent {
    float currentHealth;
    float maxHealth;

    HealthComponent(float max = 100.0f) 
        : currentHealth(max), maxHealth(max) {}
};

struct ManaComponent {
    float currentMana;
    float maxMana;
    float manaRegenRate;

    ManaComponent(float max = 100.0f, float regen = 10.0f) 
        : currentMana(max), maxMana(max), manaRegenRate(regen) {}
};

struct CombatStatsComponent {
    float attackPower;
    float defense;
    float moveRange;
    float spellPower;

    CombatStatsComponent(float atk = 10.0f, float def = 5.0f, float move = 3, float spell = 1.0f)
        : attackPower(atk), defense(def), moveRange(move), spellPower(spell) {}
};

struct BoardPositionComponent {
    sf::Vector2u position;

    BoardPositionComponent(sf::Vector2u pos = sf::Vector2u(0, 0))
        : position(pos) {}
};

struct AIControllerComponent {
    enum class Behavior {
        AGGRESSIVE,    // Moves towards nearest enemy and attacks
        DEFENSIVE,     // Stays near starting position, attacks enemies in range
        SUPPORT       // Prioritizes helping allies with buffs/healing
    };

    Behavior behavior;
    float aggroRange;

    AIControllerComponent(Behavior b = Behavior::AGGRESSIVE, float range = 5.0f)
        : behavior(b), aggroRange(range) {}
};

} // namespace fight

