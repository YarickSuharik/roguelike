using System.Text;

namespace RL;

public static class Program
{
    private static readonly string[] MapRelativeParts = { "RL_Data", "maps", "start_room.txt" };

    public static void Main(string[] args)
    {
        try
        {
            Console.OutputEncoding = Encoding.UTF8;
        }
        catch (IOException)
        {
            // при перенаправленном выводе кодировку консоли задать нельзя
        }

        DemoFindActor();
        DemoOperators();
        DemoInternalAccess();
        DemoTemplateFunction();
        DemoControllerList();

        if (Console.IsInputRedirected || args.Contains("--demo-only")) return;

        Console.WriteLine("\nPress any key to start the game.");
        Console.ReadKey(intercept: true);
        RunGame();
    }

    // карта ищется рядом с текущей папкой, а затем вверх от папки exe
    private static string? ResolveMapPath()
    {
        string relative = Path.Combine(MapRelativeParts);
        if (File.Exists(relative)) return relative;

        DirectoryInfo? directory = new DirectoryInfo(AppContext.BaseDirectory);

        while (directory is not null)
        {
            string candidate = Path.Combine(directory.FullName, Path.Combine(MapRelativeParts));
            if (File.Exists(candidate)) return candidate;

            directory = directory.Parent;
        }

        return null;
    }

    private static void ClearScreen()
    {
        try
        {
            Console.Clear();
        }
        catch (IOException)
        {
            Console.WriteLine();
        }
    }

    private static void PauseIfInteractive()
    {
        if (Console.IsInputRedirected) return;

        Console.WriteLine("\nPress any key to continue.");
        Console.ReadKey(intercept: true);
    }

    private static void DemoFindActor()
    {
        ClearScreen();
        Console.WriteLine("=== overloaded FindActor ===");

        var world = new World();
        Skeleton skeleton = world.SpawnActor(w => new Skeleton("SearchSkeleton", new Position(18, 4), w, 'S'));

        Actor? byName = world.FindActor("SearchSkeleton");
        Actor? byPosition = world.FindActor(new Position(18, 4));

        if (byName is not null)
        {
            Console.WriteLine($"found by name: {byName.Name} at {byName.Location}");
        }

        if (byPosition is not null)
        {
            Console.WriteLine($"found by position: {byPosition.Name} at {byPosition.Location}");
        }

        world.DestroyActor(skeleton);

        PauseIfInteractive();
    }

    private static void DemoOperators()
    {
        ClearScreen();
        Console.WriteLine("=== operator overloading ===");

        Position a = new Position(2, 3);
        Position b = new Position(4, 5);
        Position sum = a + b;
        Console.WriteLine($"a + b = {sum}");

        a += b;
        Console.WriteLine($"a += b -> {a}");

        var first = new Skeleton("First", new Position(0, 0), null, 'S', new List<string> { "bone" });
        var second = new Skeleton("Second", new Position(0, 0), null, 'S', new List<string> { "gold" });

        Console.WriteLine($"first == second: {first == second}");
        Console.WriteLine($"first != second: {first != second}");
        Console.WriteLine($"Equals: {first.Equals(second)}");
        Console.WriteLine($"CompareTo < 0: {first.CompareTo(second) < 0}");

        PauseIfInteractive();
    }
    private static void DemoInternalAccess()
    {
        ClearScreen();
        Console.WriteLine("=== internal access (analog of friend) ===");

        var skeleton = new Skeleton("Printed", new Position(0, 0), null, 'S', new List<string> { "gold" });
        Console.WriteLine(SkeletonFormatter.Format(skeleton));
        Console.WriteLine($"ToString: {skeleton}");

        PauseIfInteractive();
    }
    private static void DemoTemplateFunction()
    {
        ClearScreen();
        Console.WriteLine("=== generic method with INumber<T> ===");

        var integers = new List<int> { 1, 2, 3 };
        var doubles = new List<double> { 1.5, 2.5, 3.0 };

        Console.WriteLine($"sum of ints: {NumericUtils.SumValues(integers)}");
        Console.WriteLine($"sum of doubles: {NumericUtils.SumValues(doubles)}");

        PauseIfInteractive();
    }
    private static void DemoControllerList()
    {
        ClearScreen();
        Console.WriteLine("=== generic class BehaviorList<T> ===");

        var randomBehaviors = new BehaviorList<RandomWalkBehavior>();
        randomBehaviors.Add(new RandomWalkBehavior());
        randomBehaviors.Add(new RandomWalkBehavior());

        var chaseBehaviors = new BehaviorList<ChasePlayerBehavior>();
        chaseBehaviors.Add(new ChasePlayerBehavior());

        Console.WriteLine($"random behaviors: {randomBehaviors.Count}");
        Console.WriteLine($"chase behaviors: {chaseBehaviors.Count}");
        Console.WriteLine($"first random: {randomBehaviors.NameAt(0)}");
        Console.WriteLine($"first chase: {chaseBehaviors.NameAt(0)}");
        Console.WriteLine($"RandomWalkBehavior in random list: {randomBehaviors.CountOf<RandomWalkBehavior>()}");
        Console.WriteLine($"ChasePlayerBehavior in random list: {randomBehaviors.CountOf<ChasePlayerBehavior>()}");

        PauseIfInteractive();
    }
    private static void RunGame()
    {
        Console.WriteLine("\n=== game ===");

        string? mapPath = ResolveMapPath();
        if (mapPath is null)
        {
            Console.WriteLine("Failed to load map data.");
            return;
        }

        var world = new World();

        using var source = new MapSource(mapPath);

        if (!world.InitializeMap(source.ReadAllLines()))
        {
            Console.WriteLine("Failed to load map data.");
            return;
        }

        var camera = new Camera(new Position(0, 0), 41, 31, world);
        world.RegisterCamera(camera);

        PlayerCharacter player = world.SpawnActor(w => new PlayerCharacter("Hero", new Position(5, 4), w, '@'));
        world.SetPlayerCharacter(player);
        camera.TrackedActor = player;

        Skeleton skeleton = world.SpawnActor(w => new Skeleton("Skeleton", new Position(18, 4), w, 'S'));

        camera.Refresh();

        while (true)
        {
            player.Controller?.Update();
            skeleton.Controller?.Update();
        }
    }
}