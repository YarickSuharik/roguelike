namespace RL;

public sealed class Extraction : Actor
{
    public Extraction(string name, Position startPosition, World? worldContext, char symbol)
        : base(name, startPosition, worldContext, symbol)
    {
    }

    public override bool OnCollisionEvent(Actor other)
    {
        if (other is not PlayerCharacter player)
        {
            return true;
        }

        player.GetWorldContext()?.RequestExtract();
        return false;
    }
}
