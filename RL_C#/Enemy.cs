namespace RL;

public sealed class Enemy : Character
{
    private bool dead;

    public Enemy(string name, Position startPosition, World? worldContext, char symbol)
        : base(name, startPosition, worldContext, symbol)
    {
    }

    public int AggressionRadius { get; private set; } = 10;

    public override void OnSpawned()
    {
        SetController(new AIController());
    }

    public void SetAggressionRadius(int value) => AggressionRadius = Math.Max(0, value);

    public void InitializeRandomItems()
    {
        ItemFactory.FillWithRandomItems(Inventory);

        while (Inventory.Items.Count > 0)
        {
            if (Random.Shared.Next(100) >= 25)
            {
                break;
            }

            int index = Random.Shared.Next(Inventory.Items.Count);
            if (!EquipItem(index))
            {
                break;
            }
        }
    }

    public override bool OnCollisionEvent(Actor other)
    {
        if (dead)
        {
            return false;
        }

        if (other is not PlayerCharacter player)
        {
            return true;
        }

        CombatResult result = Combat.Run(this, player);
        if (result == CombatResult.EnemyDefeated)
        {
            dead = true;
            return false;
        }

        if (result == CombatResult.PlayerDefeated)
        {
            player.Die();
        }

        return true;
    }

    public string ArtFileName => Name + ".txt";

    public override bool IsDead() => dead;

    public void Kill() => dead = true;
}
