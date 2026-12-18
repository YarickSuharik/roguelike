namespace RL;

public sealed class Chest : Actor
{
    public Chest(string name, Position startPosition, World? worldContext, char symbol)
        : base(name, startPosition, worldContext, symbol)
    {
        ItemFactory.FillWithRandomItems(Inventory);
    }

    public Inventory Inventory { get; } = new();
    public bool Destroyed { get; private set; }

    public override bool OnCollisionEvent(Actor other)
    {
        if (other is Character character)
        {
            character.Inventory.TransferFrom(Inventory);
        }

        Destroyed = true;
        return false;
    }
}
