namespace RL;

public sealed class ChasePlayerBehavior : IMoveBehavior
{
    public string Name => "chase player";

    public bool MakeStep(Character character)
    {
        World? world = character.GetWorldContext();
        PlayerCharacter? player = world?.PlayerCharacter;

        if (player is null) return false;

        Position target = player.Location;
        Position current = character.Location;

        int dx = Math.Sign(target.X - current.X);
        int dy = Math.Sign(target.Y - current.Y);

        if (dx == 0 && dy == 0) return false;

        if (character.MoveRelative(dx, dy)) return true;
        if (dx != 0 && character.MoveRelative(dx, 0)) return true;
        if (dy != 0 && character.MoveRelative(0, dy)) return true;

        return false;
    }

    public IMoveBehavior Clone() => new ChasePlayerBehavior();
}