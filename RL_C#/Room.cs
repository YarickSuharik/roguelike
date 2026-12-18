namespace RL;

public sealed class Room : Actor
{
    private static readonly string[] RoomFiles =
    {
        "[R]-Room1.txt",
        "[R]-Room2.txt",
        "[R]-TreasureRoom.txt"
    };

    public Room(string name, Position startPosition, World? worldContext, char symbol)
        : base(name, startPosition, worldContext, symbol)
    {
    }

    public string RoomFileName { get; set; } = string.Empty;
    public bool IsReturnRoom { get; private set; }
    public MapState? RoomState { get; private set; }

    public static string RandomRoomFileName() => RoomFiles[Random.Shared.Next(RoomFiles.Length)];

    public void SetReturnRoom(bool value) => IsReturnRoom = value;
    public void SetRoomState(MapState? value) => RoomState = value;

    public override bool OnCollisionEvent(Actor other)
    {
        if (other is not PlayerCharacter player)
        {
            return true;
        }

        World? world = player.GetWorldContext();
        if (world is null)
        {
            return true;
        }

        Position from = player.Location;
        Position to = Location;
        int dx = Math.Sign(to.X - from.X);
        int dy = Math.Sign(to.Y - from.Y);

        if (IsReturnRoom)
        {
            world.QueueRoomExit(new Position(dx, dy));
        }
        else
        {
            world.QueueRoomEntry(this, new Position(dx, dy));
        }

        return false;
    }
}
