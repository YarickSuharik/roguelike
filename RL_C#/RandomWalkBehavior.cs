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

        return order.Any(index =>
        {
            (int dx, int dy) = Directions[index];
            return character.MoveRelative(dx, dy);
        });
    }

    public IMoveBehavior Clone() => new RandomWalkBehavior();
}