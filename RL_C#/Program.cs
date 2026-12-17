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