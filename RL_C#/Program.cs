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

        DemoContainers();
        DemoAlgorithms();
        DemoVariant();
        DemoCaptures();
        DemoFunctionField();
        DemoGenericMethod();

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

    private static void DemoContainers()
    {
        ClearScreen();
        Console.WriteLine("=== containers ===");

        string[] actions = { "move", "attack", "loot" };
        Console.WriteLine($"array actions: {string.Join(", ", actions)}");

        var controllers = new List<BaseController>
        {
            new PlayerController(),
            new AIController()
        };
        Console.WriteLine($"List<BaseController>: {controllers.Count}, first: {controllers[0].Describe()}, second: {controllers[1].Describe()}");

        int[] steps = { 1, 2, 3 };
        ReadOnlySpan<int> slice = steps.AsSpan(1);
        Console.WriteLine($"ReadOnlySpan<int> slice sum: {NumericUtils.SumValues(slice)}");

        var world = new World();
        world.LogTurn("hero spawned");
        world.LogTurn("skeleton moves");
        Console.WriteLine($"LinkedList<string> turn log: {string.Join(" | ", world.TurnLog)}");

        Console.WriteLine("SortedDictionary loot prices: " + string.Join(", ", world.LootPrices.Select(entry => $"{entry.Key}={entry.Value}")));
        Console.WriteLine($"price of gold: {world.GetLootPrice("gold")}");

        PauseIfInteractive();
    }

    private static void DemoAlgorithms()
    {
        ClearScreen();
        Console.WriteLine("=== algorithms (LINQ) ===");

        var skeletons = new List<Skeleton>
        {
            new Skeleton("Alpha", new Position(0, 0), null, 'S', new List<string> { "bone" }),
            new Skeleton("Beta", new Position(1, 0), null, 'S', new List<string> { "gold" }),
            new Skeleton("Gamma", new Position(2, 0), null, 'S', new List<string> { "bone gold" }),
            new Skeleton("Delta", new Position(3, 0), null, 'S', new List<string> { "gem" })
        };

        Skeleton minBy = skeletons.MinBy(skeleton => skeleton.InventoryNumber)!;
        Skeleton maxBy = skeletons.MaxBy(skeleton => skeleton.GetLoot().Length)!;
        int minInventory = skeletons.Min(skeleton => skeleton.InventoryNumber);
        int maxLootLength = skeletons.Max(skeleton => skeleton.GetLoot().Length);

        Console.WriteLine($"Min/MinBy inventory: {minBy.Name} #{minBy.InventoryNumber} (min={minInventory})");
        Console.WriteLine($"Max/MaxBy loot length: {maxBy.Name} ({maxLootLength})");

        var names = skeletons.Select(skeleton => skeleton.Name).ToList();
        Console.WriteLine($"IndexOf Gamma: {names.IndexOf("Gamma")}, Contains Delta: {names.Contains("Delta")}");

        var goldSkeleton = skeletons.FirstOrDefault(skeleton => skeleton.HasLoot("gold"));
        Console.WriteLine($"FirstOrDefault loot gold: {(goldSkeleton is null ? "not found" : goldSkeleton.Name)}");

        var goldenNames = skeletons.Where(skeleton => skeleton.HasLoot("gold")).Select(skeleton => skeleton.Name).ToList();
        Console.WriteLine($"Where/Select/ToList for gold: {string.Join(", ", goldenNames)}");

        var removable = new List<string> { "bone", "gold", "gem", "gold" };
        removable.RemoveAll(item => item == "gold");
        Console.WriteLine($"after RemoveAll(gold): {string.Join(", ", removable)}");

        var sorted = new List<Skeleton>(skeletons);
        sorted.Sort((a, b) => string.Compare(a.GetLoot(), b.GetLoot(), StringComparison.Ordinal));
        Console.WriteLine($"Sort by loot: {string.Join(", ", sorted.Select(skeleton => $"{skeleton.Name}:{skeleton.GetLoot()}"))}");

        var orderedByLoot = skeletons.OrderBy(skeleton => skeleton.GetLoot()).Select(skeleton => skeleton.Name).ToList();
        Console.WriteLine($"OrderBy loot: {string.Join(", ", orderedByLoot)}");

        bool anyGem = skeletons.Any(skeleton => skeleton.HasLoot("gem"));
        Console.WriteLine($"Any gem: {anyGem}");

        PauseIfInteractive();
    }
    private static string DescribeDrop(LootDrop drop) => drop switch
    {
        ItemDrop item => $"item: {item.Name}",
        GoldDrop gold => $"gold: {gold.Amount}",
        _ => "unknown"
    };

    private static void DemoVariant()
    {
        ClearScreen();
        Console.WriteLine("=== variant analog: records and switch ===");

        var drops = new List<LootDrop>
        {
            new ItemDrop("bone"),
            new GoldDrop(25),
            new ItemDrop("gem"),
            new GoldDrop(10)
        };

        foreach (string description in drops.Select(DescribeDrop))
        {
            Console.WriteLine(description);
        }

        PauseIfInteractive();
    }
    private static void DemoCaptures()
    {
        ClearScreen();
        Console.WriteLine("=== captures ===");

        int counter = 1;
        Func<int> readCounter = () => counter;
        counter = 42;
        Console.WriteLine($"captured variable after change: {readCounter()}");

        int saved = 1;
        Func<int> byValueCopy = () => saved;
        counter = 100;
        Console.WriteLine($"saved copy: {byValueCopy()}, captured variable: {readCounter()}");

        var world = new World();
        world.SpawnActor(w => new PlayerCharacter("CaptureHero", new Position(5, 4), w, '@'));
        world.SpawnActor(w => new Skeleton("CaptureSkeleton", new Position(18, 4), w, 'S'));
        Console.WriteLine("actors described with implicit [this]:");
        Console.WriteLine(string.Join("\n", world.DescribeActors()));

        PauseIfInteractive();
    }
    private static void DemoFunctionField()
    {
        ClearScreen();
        Console.WriteLine("=== Func field ===");

        var skeleton = new Skeleton("FuncSkeleton", new Position(0, 0), null, 'S', new List<string> { "gold" });
        skeleton.SetBehavior(s => $"{s.Name} guards {s.GetLoot()}");
        Console.WriteLine($"behavior: {skeleton.Act()}");

        skeleton.SetBehavior(s => $"{s.Name} flees with {s.GetLoot()}");
        Console.WriteLine($"behavior: {skeleton.Act()}");

        PauseIfInteractive();
    }
    private static void DemoGenericMethod()
    {
        ClearScreen();
        Console.WriteLine("=== generic local function instead of generic lambda ===");

        static string DescribeLocal<TValue>(TValue value) => $"value: {value}";

        Console.WriteLine(DescribeLocal(7));
        Console.WriteLine(DescribeLocal("loot"));
        Console.WriteLine(DescribeLocal(new Skeleton("GenericSkeleton", new Position(0, 0), null, 'S', new List<string> { "gold" })));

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