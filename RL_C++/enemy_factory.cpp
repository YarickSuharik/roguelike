#include "enemy_factory.hpp"
#include <array>
#include <random>

namespace rl {

    namespace {

        const std::array<EnemyTemplate, 7> ENEMY_TEMPLATES = {{
            { "Skeleton-Army", 'A', 50, 0, 5, 0, 3, 1 },
            { "Skeleton-Gunner", 'G', 10, 1, 4, 0, 15, 1 },
            { "Fire-Skeleton", 'F', 15, 0, 4, 20, 10, 1 },
            { "Seven", '7', 20, 3, 4, 0, 10, 1 },
            { "Shciper", 'H', 10, 1, 4, 15, 10, 1 },
            { "Squirrel", 'S', 8, 2, 3, 50, 10, 3 },
            { "Tragg", 'T', 30, 5, 5, 20, 5, 1 }
        }};

    }

    const EnemyTemplate* findEnemyTemplate(char symbol) {
        for (const EnemyTemplate& enemy : ENEMY_TEMPLATES) {
            if (enemy.symbol == symbol) {
                return &enemy;
            }
        }
        return nullptr;
    }

    const EnemyTemplate& randomEnemyTemplate() {
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<std::size_t> distribution(0, ENEMY_TEMPLATES.size() - 1);
        return ENEMY_TEMPLATES[distribution(generator)];
    }

}
