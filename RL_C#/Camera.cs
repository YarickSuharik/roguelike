using System.Text;

namespace RL;

public sealed class Camera
{
    private readonly int width;
    private readonly int height;

    public Camera(Position startPosition, int width, int height)
    {
        Location = startPosition;
        this.width = width;
        this.height = height;
    }

    public Position Location { get; set; }
    public Actor? TrackedActor { get; set; }

    public void Refresh(World world)
    {
        int startX = Location.X;
        int startY = Location.Y;

        if (TrackedActor is not null)
        {
            startX = TrackedActor.Location.X - width / 2;
            startY = TrackedActor.Location.Y - height / 2;
        }

        char[] snapshot = new char[width * height];
        Array.Fill(snapshot, ' ');

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                snapshot[y * width + x] = world.GetTileAt(new Position(startX + x, startY + y));
            }
        }

        foreach (Actor actor in world.Actors)
        {
            int x = actor.Location.X - startX;
            int y = actor.Location.Y - startY;
            if (x >= 0 && x < width && y >= 0 && y < height)
            {
                snapshot[y * width + x] = actor.Symbol;
            }
        }

        var frame = new StringBuilder(height * (width + 1));
        for (int y = 0; y < height; y++)
        {
            frame.Append(snapshot, y * width, width);
            frame.Append('\n');
        }

        Ui.ClearScreen();
        Console.Write(frame.ToString());
    }

    public bool IsVisible(Position position)
    {
        int startX = Location.X;
        int startY = Location.Y;

        if (TrackedActor is not null)
        {
            startX = TrackedActor.Location.X - width / 2;
            startY = TrackedActor.Location.Y - height / 2;
        }

        return position.X >= startX && position.X < startX + width &&
               position.Y >= startY && position.Y < startY + height;
    }
}
