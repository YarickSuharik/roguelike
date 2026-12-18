#pragma once
#include <string>

namespace rl {

    struct EnemyTemplate {
        std::string name;
        char symbol;
        int maxHp;
        int hpRegen;
        int damage;
        int armor;
        int aggressionRadius;
        int steps;
    };

    const EnemyTemplate* findEnemyTemplate(char symbol);
    const EnemyTemplate& randomEnemyTemplate();

}
