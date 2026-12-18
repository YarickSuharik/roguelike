namespace RL;

public class Actor
{
    public Actor(string name, Position startPosition, World? worldContext, char symbol)
    {
        Name = name;
        Symbol = symbol;
        Location = startPosition;
        WorldContext = worldContext;
    }

    public string Name { get; }
    public char Symbol { get; }
    public Position Location { get; private set; }
    protected World? WorldContext { get; }

    public World? GetWorldContext() => WorldContext;

    public virtual void OnSpawned() { }

    public virtual bool OnCollisionEvent(Actor other) => true;

    public bool SetActorLocation(Position newPosition)
    {
        if (WorldContext is null)
        {
            return false;
        }

        if (!WorldContext.CanMoveTo(this, newPosition))
        {
            return false;
        }

        Location = newPosition;
        return true;
    }

    public override string ToString() => $"{Name} [{Symbol}] at {Location}";
}
