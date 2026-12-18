namespace RL;

public sealed class World
{
    private readonly List<Actor> actors = new();
    private readonly List<Character> characters = new();
    private readonly Camera camera = new(new Position(0, 0), 81, 21);
    private char[]? tileMap;
    private int mapWidth;
    private int mapHeight;
    private bool extracted;
    private string currentMapFileName = string.Empty;
    private string savedMainMapFileName = string.Empty;
    private Position returnPortalPosition;
    private MapState? savedMainState;
    private Room? currentRoom;
    private bool inRoom;
    private bool mapChanged;
    private Room? pendingRoom;
    private Position pendingRoomDirection;
    private bool pendingRoomExit;
    private Position pendingRoomExitDirection;

    public IReadOnlyList<Actor> Actors => actors;
    public IReadOnlyList<Character> Characters => characters;
    public PlayerCharacter? Player { get; private set; }
    public Camera CameraContext => camera;

    public void RefreshCamera() => camera.Refresh(this);

    public T SpawnActor<T>(Func<World, T> factory) where T : Actor
    {
        T actor = factory(this);
        Position? free = FindNearestFreePosition(actor.Location);
        if (free is null)
        {
            throw new InvalidOperationException("No free position for actor");
        }

        actor.SetActorLocation(free.Value);
        actors.Add(actor);
        if (actor is Character character)
        {
            characters.Add(character);
        }

        actor.OnSpawned();
        return actor;
    }

    public bool InitializeMap(string mapFileName, bool asRoom = false, bool spawnPlayer = true)
    {
        ClearWorldData();

        string? fullPath = DataPaths.FindFile(Path.Combine("RL_Data", "maps", mapFileName));
        if (fullPath is null)
        {
            Console.WriteLine($"[World Error] Failed to find map file: {mapFileName}");
            return false;
        }

        string[] lines = File.ReadAllLines(fullPath);
        if (lines.Length == 0)
        {
            return false;
        }

        mapHeight = lines.Length;
        mapWidth = lines.Max(line => line.Length);
        tileMap = new char[mapWidth * mapHeight];
        Array.Fill(tileMap, ' ');

        var playerSpawns = new List<Position>();
        var enemySpawns = new List<(Position Position, char Marker)>();
        var chestSpawns = new List<Position>();
        var extractionSpawns = new List<Position>();
        var roomSpawns = new List<Position>();

        for (int y = 0; y < mapHeight; y++)
        {
            string line = lines[y];
            for (int x = 0; x < mapWidth; x++)
            {
                char symbol = x < line.Length ? line[x] : ' ';
                if (symbol == '@')
                {
                    playerSpawns.Add(new Position(x, y));
                    tileMap[y * mapWidth + x] = ' ';
                }
                else if (symbol == 'C')
                {
                    chestSpawns.Add(new Position(x, y));
                    tileMap[y * mapWidth + x] = ' ';
                }
                else if (symbol == 'X')
                {
                    extractionSpawns.Add(new Position(x, y));
                    tileMap[y * mapWidth + x] = ' ';
                }
                else if (symbol == 'R')
                {
                    roomSpawns.Add(new Position(x, y));
                    tileMap[y * mapWidth + x] = ' ';
                }
                else if (symbol == 'E' || EnemyFactory.Find(symbol) is not null)
                {
                    enemySpawns.Add((new Position(x, y), symbol));
                    tileMap[y * mapWidth + x] = ' ';
                }
                else
                {
                    tileMap[y * mapWidth + x] = symbol;
                }
            }
        }

        if (spawnPlayer)
        {
            foreach (Position position in playerSpawns)
            {
                Player = SpawnActor(w => new PlayerCharacter("Player", position, w, '@'));
            }
        }

        foreach ((Position position, char marker) in enemySpawns)
        {
            EnemyTemplate? data = marker == 'E'
                ? EnemyFactory.RandomTemplate()
                : EnemyFactory.Find(marker);

            if (data is null)
            {
                continue;
            }

            Enemy enemy = SpawnActor(w => new Enemy(data.Name, position, w, data.Symbol));
            enemy.SetMaxHp(data.MaxHp);
            enemy.SetHp(data.MaxHp);
            enemy.SetHpRegen(data.HpRegen);
            enemy.SetDamage(data.Damage);
            enemy.SetArmor(data.Armor);
            enemy.SetAggressionRadius(data.AggressionRadius);
            enemy.SetSteps(data.Steps);
            enemy.InitializeRandomItems();
        }

        foreach (Position position in chestSpawns)
        {
            SpawnActor(w => new Chest("Chest", position, w, 'C'));
        }

        foreach (Position position in extractionSpawns)
        {
            SpawnActor(w => new Extraction("Extraction", position, w, 'X'));
        }

        foreach (Position position in roomSpawns)
        {
            Room room = SpawnActor(w => new Room("Room", position, w, 'R'));
            if (asRoom)
            {
                room.SetReturnRoom(true);
            }
            else
            {
                room.RoomFileName = Room.RandomRoomFileName();
            }
        }

        currentMapFileName = mapFileName;
        inRoom = asRoom;

        if (!asRoom && spawnPlayer)
        {
            PrecreateRoomStates();
        }

        if (!asRoom)
        {
            camera.TrackedActor = Player;
            camera.Refresh(this);
        }

        return true;
    }

    private void ClearWorldData()
    {
        tileMap = null;
        mapWidth = 0;
        mapHeight = 0;
        actors.Clear();
        characters.Clear();
        Player = null;
        extracted = false;
        currentMapFileName = string.Empty;
        savedMainMapFileName = string.Empty;
        returnPortalPosition = new Position();
        savedMainState = null;
        currentRoom = null;
        inRoom = false;
        mapChanged = false;
        pendingRoom = null;
        pendingRoomDirection = new Position();
        pendingRoomExit = false;
        pendingRoomExitDirection = new Position();
        camera.TrackedActor = null;
    }

    private MapState CaptureStateWithoutPlayer()
    {
        var state = new MapState
        {
            TileMap = tileMap is null ? Array.Empty<char>() : (char[])tileMap.Clone(),
            Width = mapWidth,
            Height = mapHeight,
            Actors = actors.Where(actor => !ReferenceEquals(actor, Player)).ToList(),
            Characters = characters.Where(character => !ReferenceEquals(character, Player)).ToList()
        };
        return state;
    }

    private void ApplyState(MapState state)
    {
        tileMap = (char[])state.TileMap.Clone();
        mapWidth = state.Width;
        mapHeight = state.Height;
        actors.Clear();
        actors.AddRange(state.Actors);
        characters.Clear();
        characters.AddRange(state.Characters);
        Player = null;
        extracted = false;
        camera.TrackedActor = null;
    }

    private void AttachPlayer(PlayerCharacter player, Position position)
    {
        if (!player.SetActorLocation(position))
        {
            Position? free = FindNearestFreePosition(position);
            if (free is not null)
            {
                player.SetActorLocation(free.Value);
            }
        }

        Player = player;
        actors.Add(player);
        characters.Add(player);
        camera.TrackedActor = player;
        camera.Refresh(this);
    }

    private void PrecreateRoomStates()
    {
        PlayerCharacter? player = Player;
        if (player is null)
        {
            return;
        }

        MapState mainState = CaptureStateWithoutPlayer();
        string mainMap = currentMapFileName;
        List<Room> rooms = actors.OfType<Room>().Where(room => !room.IsReturnRoom).ToList();

        foreach (Room room in rooms)
        {
            if (room.RoomState is not null)
            {
                continue;
            }

            if (string.IsNullOrEmpty(room.RoomFileName))
            {
                room.RoomFileName = Room.RandomRoomFileName();
            }

            if (!InitializeMap(room.RoomFileName, asRoom: true, spawnPlayer: false))
            {
                ApplyState(mainState);
                AttachPlayer(player, player.Location);
                currentMapFileName = mainMap;
                inRoom = false;
                continue;
            }

            room.SetRoomState(CaptureStateWithoutPlayer());

            ApplyState(mainState);
            AttachPlayer(player, player.Location);
            currentMapFileName = mainMap;
            inRoom = false;
        }
    }

    public void QueueRoomEntry(Room room, Position direction)
    {
        pendingRoom = room;
        pendingRoomDirection = direction;
    }

    public void QueueRoomExit(Position direction)
    {
        pendingRoomExit = true;
        pendingRoomExitDirection = direction;
    }

    private void ProcessPendingRoomTransition()
    {
        if (pendingRoomExit)
        {
            pendingRoomExit = false;
            ExitRoom(pendingRoomExitDirection);
            return;
        }

        if (pendingRoom is not null)
        {
            Room room = pendingRoom;
            pendingRoom = null;
            EnterRoom(room, pendingRoomDirection);
        }
    }

    private void EnterRoom(Room room, Position direction)
    {
        PlayerCharacter? player = Player;
        MapState? roomState = room.RoomState;
        if (player is null || roomState is null)
        {
            return;
        }

        savedMainState = CaptureStateWithoutPlayer();
        savedMainMapFileName = currentMapFileName;
        returnPortalPosition = room.Location;

        ApplyState(roomState);
        currentRoom = room;
        inRoom = true;
        currentMapFileName = room.RoomFileName;

        Position roomRPosition = new(mapWidth / 2, mapHeight / 2);
        Room? returnRoom = actors.OfType<Room>().FirstOrDefault(actor => actor.IsReturnRoom);
        if (returnRoom is not null)
        {
            roomRPosition = returnRoom.Location;
        }

        AttachPlayer(player, roomRPosition + direction);
        mapChanged = true;
    }

    private void ExitRoom(Position direction)
    {
        PlayerCharacter? player = Player;
        if (player is null || currentRoom is null || savedMainState is null)
        {
            return;
        }

        currentRoom.SetRoomState(CaptureStateWithoutPlayer());
        Position returnPosition = returnPortalPosition + direction;
        string mainMap = savedMainMapFileName;

        ApplyState(savedMainState);
        savedMainState = null;
        currentRoom = null;
        savedMainMapFileName = string.Empty;
        returnPortalPosition = new Position();
        inRoom = false;
        currentMapFileName = mainMap;

        AttachPlayer(player, returnPosition);
        mapChanged = true;
    }

    public void RunGame()
    {
        while (true)
        {
            PlayerCharacter? player = Player;
            if (player is null || player.IsDead())
            {
                break;
            }

            var turnCharacters = characters.ToList();
            bool localMapChange = false;

            foreach (Character character in turnCharacters)
            {
                bool isEnemy = character is Enemy;

                for (int step = 0; step < character.Steps; step++)
                {
                    if (character.IsDead())
                    {
                        break;
                    }

                    BaseController? controller = character.Controller;
                    if (controller is null)
                    {
                        break;
                    }

                    bool visible = isEnemy && camera.IsVisible(character.Location);
                    if (visible && controller.WouldMove())
                    {
                        Thread.Sleep(100);
                    }

                    controller.Update();
                    RemoveDeadActors();
                    ProcessPendingRoomTransition();

                    if (mapChanged)
                    {
                        mapChanged = false;
                        localMapChange = true;
                        break;
                    }

                    if (extracted)
                    {
                        return;
                    }

                    if (Player is null || Player.IsDead())
                    {
                        return;
                    }

                    if (!isEnemy || visible)
                    {
                        camera.Refresh(this);
                    }
                }

                if (localMapChange)
                {
                    break;
                }
            }

            if (localMapChange)
            {
                continue;
            }

            foreach (Character character in characters)
            {
                character.DealHeal();
            }
        }
    }

    private void RemoveDeadActors()
    {
        characters.RemoveAll(character => character is Enemy enemy && enemy.IsDead());
        actors.RemoveAll(actor =>
            actor is Enemy enemy && enemy.IsDead() ||
            actor is Chest chest && chest.Destroyed);
    }

    public void RequestExtract() => extracted = true;
    public bool WasExtracted() => extracted;

    public Position? FindNearestFreePosition(Position startPos)
    {
        if (mapWidth <= 0 || mapHeight <= 0)
        {
            return null;
        }

        Position start = new(
            Math.Clamp(startPos.X, 0, mapWidth - 1),
            Math.Clamp(startPos.Y, 0, mapHeight - 1));

        bool IsFree(Position position)
        {
            CellContent content = GetObjectOnPos(position);
            return !content.IsWall && content.Actor is null;
        }

        if (IsFree(start))
        {
            return start;
        }

        var visited = new bool[mapHeight, mapWidth];
        var queue = new Queue<Position>();
        queue.Enqueue(start);
        visited[start.Y, start.X] = true;

        (int dx, int dy)[] offsets =
        {
            (0, -1), (1, -1), (1, 0), (1, 1),
            (0, 1), (-1, 1), (-1, 0), (-1, -1)
        };

        while (queue.Count > 0)
        {
            Position current = queue.Dequeue();
            foreach ((int dx, int dy) in offsets)
            {
                Position next = new(current.X + dx, current.Y + dy);
                if (next.X < 0 || next.X >= mapWidth || next.Y < 0 || next.Y >= mapHeight ||
                    visited[next.Y, next.X])
                {
                    continue;
                }

                if (IsFree(next))
                {
                    return next;
                }

                visited[next.Y, next.X] = true;
                queue.Enqueue(next);
            }
        }

        return null;
    }

    public List<Position> FindPath(Position from, Position to)
    {
        var path = new List<Position>();
        if (tileMap is null || mapWidth <= 0 || mapHeight <= 0 ||
            !IsInsideMap(from) || !IsInsideMap(to) ||
            GetTileAt(from) != ' ' || GetTileAt(to) != ' ')
        {
            return path;
        }

        int total = mapWidth * mapHeight;
        int start = from.Y * mapWidth + from.X;
        int goal = to.Y * mapWidth + to.X;
        int[] parent = Enumerable.Repeat(-1, total).ToArray();
        bool[] visited = new bool[total];
        var queue = new Queue<int>();
        parent[start] = start;
        visited[start] = true;
        queue.Enqueue(start);

        (int dx, int dy)[] offsets =
        {
            (0, -1), (1, -1), (1, 0), (1, 1),
            (0, 1), (-1, 1), (-1, 0), (-1, -1)
        };

        while (queue.Count > 0)
        {
            int currentIndex = queue.Dequeue();
            if (currentIndex == goal)
            {
                break;
            }

            Position current = new(currentIndex % mapWidth, currentIndex / mapWidth);
            foreach ((int dx, int dy) in offsets)
            {
                Position next = new(current.X + dx, current.Y + dy);
                if (!IsInsideMap(next))
                {
                    continue;
                }

                int nextIndex = next.Y * mapWidth + next.X;
                if (visited[nextIndex] || GetTileAt(next) != ' ')
                {
                    continue;
                }

                if (dx != 0 && dy != 0 &&
                    (GetTileAt(new Position(current.X + dx, current.Y)) != ' ' ||
                     GetTileAt(new Position(current.X, current.Y + dy)) != ' '))
                {
                    continue;
                }

                visited[nextIndex] = true;
                parent[nextIndex] = currentIndex;
                queue.Enqueue(nextIndex);
            }
        }

        if (!visited[goal])
        {
            return path;
        }

        int traceIndex = goal;
        while (traceIndex != start)
        {
            path.Add(new Position(traceIndex % mapWidth, traceIndex / mapWidth));
            traceIndex = parent[traceIndex];
        }

        path.Add(from);
        path.Reverse();
        return path;
    }

    public CellContent GetObjectOnPos(Position position)
    {
        if (!IsInsideMap(position) || tileMap is null || GetTileAt(position) != ' ')
        {
            return new CellContent(true, null);
        }

        return new CellContent(false, GetActorAt(position));
    }

    public bool CanMoveTo(Actor movingActor, Position targetPosition)
    {
        CellContent content = GetObjectOnPos(targetPosition);
        if (content.IsWall)
        {
            return false;
        }

        if (content.Actor is not null &&
            !ReferenceEquals(content.Actor, movingActor) &&
            content.Actor.OnCollisionEvent(movingActor))
        {
            return false;
        }

        return true;
    }

    public char GetTileAt(Position position) =>
        tileMap is not null && IsInsideMap(position)
            ? tileMap[position.Y * mapWidth + position.X]
            : ' ';

    private bool IsInsideMap(Position position) =>
        position.X >= 0 && position.X < mapWidth &&
        position.Y >= 0 && position.Y < mapHeight;

    private Actor? GetActorAt(Position position) =>
        actors.FirstOrDefault(actor => actor.Location.X == position.X && actor.Location.Y == position.Y);
}
