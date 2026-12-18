#pragma once

namespace rl {

    class Enemy;
    class PlayerCharacter;

    enum class CombatResult {
        EnemyDefeated,
        PlayerDefeated,
        Escaped
    };

    class Combat {
    public:
        static CombatResult run(Enemy& enemy, PlayerCharacter& player);
    };

}
