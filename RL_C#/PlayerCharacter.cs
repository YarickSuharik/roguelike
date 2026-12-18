namespace RL;

public sealed class PlayerCharacter : Character
{
    private bool dead;

    public PlayerCharacter(string name, Position startPosition, World? worldContext, char symbol)
        : base(name, startPosition, worldContext, symbol)
    {
        SetDamage(4);
    }

    public override void OnSpawned()
    {
        SetController(new PlayerController());
    }

    public override bool OnCollisionEvent(Actor other)
    {
        if (dead)
        {
            return true;
        }

        if (other is not Enemy enemy || enemy.IsDead())
        {
            return true;
        }

        CombatResult result = Combat.Run(enemy, this);
        if (result == CombatResult.EnemyDefeated)
        {
            enemy.Kill();
        }
        else if (result == CombatResult.PlayerDefeated)
        {
            Die();
        }

        return true;
    }

    public override bool IsDead() => dead;

    public void Die() => dead = true;
}
