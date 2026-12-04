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

        DemoMultipleInheritance();
        DemoBinding();
        DemoBehaviorConfiguration();
        DemoTypeCheck();
        DemoExceptions();
        DemoComparable();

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

    private static void DemoMultipleInheritance()
    {
        ClearScreen();
        Console.WriteLine("=== multiple inheritance: BaseController + IConfigurable ===");

        var controller = new AIController();
        BaseController baseController = controller;
        IConfigurable configurable = controller;

        Console.WriteLine($"as BaseController: {baseController.Describe()}");
        Console.WriteLine($"as IConfigurable: {configurable.BehaviorName}");

        BehaviorConfig.ApplyBehavior(configurable, BehaviorConfig.ChasePlayer);
        Console.WriteLine($"after ApplyBehavior through interface: {baseController.Describe()}");

        PauseIfInteractive();
    }

    private static void DemoBinding()
    {
        ClearScreen();
        Console.WriteLine("=== early and late binding ===");

        var controller = new AIController();
        BaseController baseController = controller;

        Console.WriteLine($"non-virtual through base: {baseController.GetTypeName()}");
        Console.WriteLine($"non-virtual through object: {controller.GetTypeName()}");
        Console.WriteLine($"virtual through base: {baseController.Describe()}");
        Console.WriteLine($"virtual through object: {controller.Describe()}");

        PauseIfInteractive();
    }

    private static void DemoBehaviorConfiguration()
    {
        ClearScreen();
        Console.WriteLine("=== behavior configuration ===");

        var world = new World();
        string? mapPath = ResolveMapPath();

        if (mapPath is not null)
        {
            using var source = new MapSource(mapPath);
            world.InitializeMap(source.ReadAllLines());
        }

        PlayerCharacter hero = world.SpawnActor(w => new PlayerCharacter("DemoHero", new Position(5, 4), w, '@'));
        Skeleton skeleton = world.SpawnActor(w => new Skeleton("DemoSkeleton", new Position(14, 4), w, 'S'));

        world.SetPlayerCharacter(hero);

        BaseController? controller = skeleton.Controller;
        IConfigurable? configurable = controller as IConfigurable;

        if (controller is null || configurable is null)
        {
            Console.WriteLine("controller is not configurable");
            return;
        }

        Position start = skeleton.Location;
        Console.WriteLine($"start behavior: {configurable.BehaviorName}");

        controller.Update();
        controller.Update();
        controller.Update();

        Console.WriteLine($"after random steps: {skeleton.Location}, started at {start}");

        BehaviorConfig.ApplyBehavior(configurable, BehaviorConfig.ChasePlayer);
        Console.WriteLine($"configured behavior: {configurable.BehaviorName}");

        for (int step = 0; step < 5; step++)
        {
            controller.Update();
        }

        Console.WriteLine($"after chasing steps: {skeleton.Location}, hero at {hero.Location}");

        world.DestroyActor(hero);
        world.DestroyActor(skeleton);

        PauseIfInteractive();
    }

    private static void DemoTypeCheck()
    {
        ClearScreen();
        Console.WriteLine("=== type check: is and as ===");

        BaseController playerController = new PlayerController();
        BaseController enemyController = new AIController();

        Console.WriteLine($"player controller is IConfigurable: {playerController is IConfigurable}");
        Console.WriteLine($"enemy controller is IConfigurable: {enemyController is IConfigurable}");

        if (enemyController as IConfigurable is { } enemyConfigurable)
        {
            BehaviorConfig.ApplyBehavior(enemyConfigurable, BehaviorConfig.ChasePlayer);
            Console.WriteLine($"enemy behavior after cast: {enemyConfigurable.BehaviorName}");
        }

        if (playerController as IConfigurable is null)
        {
            Console.WriteLine("player controller is not configurable: keyboard input is its only behavior");
        }

        PauseIfInteractive();
    }

    private static void DemoExceptions()
    {
        ClearScreen();
        Console.WriteLine("=== exceptions and finally ===");

        var skeleton = new Skeleton("Bone", new Position(0, 0), null, 'S', new List<string> { "gold" });
        var empty = new Skeleton("Empty", new Position(0, 0), null, 'S');
        var giver = new Skeleton("Giver", new Position(0, 0), null, 'S', new List<string> { "gem" });

        try
        {
            skeleton.SetAvailableSteps(-2);
        }
        catch (InvalidStepCountException error)
        {
            Console.WriteLine($"caught InvalidStepCountException: {error.Message}");
        }
        finally
        {
            Console.WriteLine("finally: step count check finished");
        }

        try
        {
            skeleton.TakeLootFrom(empty);
        }
        catch (LootTransferException error)
        {
            Console.WriteLine($"caught LootTransferException: {error.Message}");
        }
        catch (Exception error)
        {
            Console.WriteLine($"caught Exception: {error.Message}");
        }
        finally
        {
            Console.WriteLine("finally: loot transfer attempt finished");
        }

        try
        {
            skeleton.TakeLootFrom(skeleton);
        }
        catch (LootTransferException error)
        {
            Console.WriteLine($"self transfer rejected: {error.Message}");
        }

        try
        {
            BehaviorConfig.ApplyBehavior(new AIController(), "teleport");
        }
        catch (ArgumentException error)
        {
            Console.WriteLine($"caught ArgumentException: {error.Message}");
        }

        skeleton.SetAvailableSteps(2);
        skeleton.TakeLootFrom(giver);

        try
        {
            Console.WriteLine($"successful steps after catch: {skeleton.AvailableSteps}");
            Console.WriteLine($"successful loot after catch: {skeleton.GetLoot()}");
        }
        finally
        {
            Console.WriteLine("finally: successful action finished");
        }

        PauseIfInteractive();
    }

    private static void DemoComparable()
    {
        ClearScreen();
        Console.WriteLine("=== standard interface IComparable ===");

        var skeletons = new List<Skeleton>
        {
            new Skeleton("Bone", new Position(0, 0), null, 'S', new List<string> { "bone" }),
            new Skeleton("Goldie", new Position(0, 0), null, 'S', new List<string> { "gold" }),
            new Skeleton("Coin", new Position(0, 0), null, 'S', new List<string> { "coin" })
        };

        Console.WriteLine("before sorting: " + string.Join(", ", skeletons.Select(skeleton => skeleton.GetLoot())));

        skeletons.Sort();

        Console.WriteLine("after sorting: " + string.Join(", ", skeletons.Select(skeleton => skeleton.GetLoot())));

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