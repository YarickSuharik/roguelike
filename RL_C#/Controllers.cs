namespace RL;

public interface IMoveBehavior
{
    bool MakeStep(Character character);
    bool WouldMove(Character character);
}

public abstract class BaseController
{
    protected Character? PossessedCharacter { get; private set; }

    public virtual void Possess(Character character)
    {
        PossessedCharacter = character;
    }

    public void Update()
    {
        if (PossessedCharacter is not null)
        {
            MakeStep();
        }
    }

    public virtual bool WouldMove() => false;
    public abstract void MakeStep();
}

public sealed class AIController : BaseController
{
    private readonly IMoveBehavior behavior = new ChasePlayerBehavior();

    public override bool WouldMove() =>
        PossessedCharacter is not null && behavior.WouldMove(PossessedCharacter);

    public override void MakeStep()
    {
        if (PossessedCharacter is not null)
        {
            behavior.MakeStep(PossessedCharacter);
        }
    }
}

public sealed class PlayerController : BaseController
{
    public override void MakeStep()
    {
        Character? character = PossessedCharacter;
        if (character is null)
        {
            return;
        }

        Ui.FlushInput();

        while (true)
        {
            ConsoleKeyInfo key = Console.ReadKey(intercept: true);

            if (key.KeyChar is 'i' or 'I')
            {
                InventoryScreen.Show(character);
                character.GetWorldContext()?.RefreshCamera();
                continue;
            }

            int dx = 0;
            int dy = 0;
            bool wantsToMove = false;

            switch (char.ToLowerInvariant(key.KeyChar))
            {
                case 'q': dx = -1; dy = -1; wantsToMove = true; break;
                case 'w': dx = 0; dy = -1; wantsToMove = true; break;
                case 'e': dx = 1; dy = -1; wantsToMove = true; break;
                case 'a': dx = -1; dy = 0; wantsToMove = true; break;
                case 'd': dx = 1; dy = 0; wantsToMove = true; break;
                case 'z': dx = -1; dy = 1; wantsToMove = true; break;
                case 'x': dx = 0; dy = 1; wantsToMove = true; break;
                case 'c': dx = 1; dy = 1; wantsToMove = true; break;
            }

            if (wantsToMove && character.MoveRelative(dx, dy))
            {
                return;
            }
        }
    }
}

public sealed class ChasePlayerBehavior : IMoveBehavior
{
    private static Position? FindNextPosition(Character character)
    {
        if (character is not Enemy enemy || enemy.IsDead())
        {
            return null;
        }

        World? world = character.GetWorldContext();
        PlayerCharacter? player = world?.Player;
        if (world is null || player is null)
        {
            return null;
        }

        Position current = character.Location;
        List<Position> path = world.FindPath(current, player.Location);
        if (path.Count < 2)
        {
            return null;
        }

        if (path.Count - 1 > enemy.AggressionRadius)
        {
            return null;
        }

        return path[1];
    }

    public bool WouldMove(Character character) => FindNextPosition(character) is not null;

    public bool MakeStep(Character character)
    {
        Position? next = FindNextPosition(character);
        if (next is null)
        {
            return false;
        }

        Position current = character.Location;
        return character.MoveRelative(next.Value.X - current.X, next.Value.Y - current.Y);
    }
}
