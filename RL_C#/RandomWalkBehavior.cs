namespace RL;

public sealed class RandomWalkBehavior : IMoveBehavior
{
    private static readonly (int Dx, int Dy)[] Directions =
    {
        (-1, -1), (0, -1), (1, -1),
        (-1, 0), (1, 0),
        (-1, 1), (0, 1), (1, 1)
    };

    public string Name => "random walk";

    public bool MakeStep(Character character)
    {
        int[] order = Enumerable.Range(0, Directions.Length).OrderBy(_ => Random.Shared.Next()).ToArray();

        foreach (int index in order)
        {
            (int dx, int dy) = Directions[index];

            if (character.MoveRelative(dx, dy)) return true;
        }

        return false;
    }

    public IMoveBehavior Clone() => new RandomWalkBehavior();
}