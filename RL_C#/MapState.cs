namespace RL;

public sealed class MapState
{
    public char[] TileMap { get; set; } = Array.Empty<char>();
    public int Width { get; set; }
    public int Height { get; set; }
    public List<Actor> Actors { get; set; } = new();
    public List<Character> Characters { get; set; } = new();
}
