namespace RL;

public struct Position
{
    public int X { get; set; }
    public int Y { get; set; }

    public Position(int x, int y)
    {
        X = x;
        Y = y;
    }

    public static Position operator +(Position left, Position right) =>
        new Position(left.X + right.X, left.Y + right.Y);

    public override string ToString() => $"({X}, {Y})";
}