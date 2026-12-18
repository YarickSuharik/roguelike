namespace RL;

public enum MainMenuResult
{
    BeginRun,
    CheckStorage,
    Exit
}

public sealed record MapEntry(string FileName, string Name, char Difficulty);

public static class Menu
{
    private static readonly string[] Title =
    {
        "████  ████  ████  █   █ █████ █     █████ █   █ █████",
        "█   █ █   █ █     █   █ █     █       █   █  █  █    ",
        "████  █   █ █  ██ █   █ ████  █       █   ███   ████ ",
        "█  █  █   █ █   █ █   █ █     █       █   █  █  █    ",
        "█   █ ████  ████  ████  █████ █████ █████ █   █ █████"
    };

    private static void PrintTitle()
    {
        foreach (string line in Title)
        {
            Console.WriteLine(line);
        }
    }

    private static string DifficultyName(char difficulty) => difficulty switch
    {
        'E' => "Easy",
        'M' => "Medium",
        'H' => "Hard",
        _ => "Unknown"
    };

    private static int DifficultyOrder(char difficulty) => difficulty switch
    {
        'E' => 0,
        'M' => 1,
        'H' => 2,
        _ => 3
    };

    public static MainMenuResult ShowMainMenu()
    {
        int selected = 0;
        const int itemCount = 2;
        Ui.FlushInput();

        while (true)
        {
            Ui.ClearScreen();
            PrintTitle();
            Console.WriteLine();
            Console.WriteLine($"{Ui.SelectionMarker(selected == 0)} 1 Begin run");
            Console.WriteLine($"{Ui.SelectionMarker(selected == 1)} 2 Check Storage");
            Console.WriteLine("\nUp/Down - select, Enter - confirm, Esc - exit");

            ConsoleKey key = Console.ReadKey(intercept: true).Key;
            if (key == ConsoleKey.Escape)
            {
                return MainMenuResult.Exit;
            }

            if (key == ConsoleKey.UpArrow)
            {
                selected = (selected + itemCount - 1) % itemCount;
            }
            else if (key == ConsoleKey.DownArrow)
            {
                selected = (selected + 1) % itemCount;
            }
            else if (key == ConsoleKey.Enter)
            {
                return selected == 0 ? MainMenuResult.BeginRun : MainMenuResult.CheckStorage;
            }
        }
    }

    public static string? ShowMapSelection()
    {
        List<MapEntry> maps = LoadMaps();
        if (maps.Count == 0)
        {
            Ui.ClearScreen();
            PrintTitle();
            Console.WriteLine("\nNo map files found in RL_Data/maps.");
            Console.WriteLine("Press any key to return.");
            Console.ReadKey(intercept: true);
            return null;
        }

        int selected = 0;
        Ui.FlushInput();

        while (true)
        {
            Ui.ClearScreen();
            PrintTitle();
            Console.WriteLine();

            for (int i = 0; i < maps.Count; i++)
            {
                Console.WriteLine($"{Ui.SelectionMarker(i == selected)} " +
                                  $"{DifficultyName(maps[i].Difficulty)} - {maps[i].Name}");
            }

            Console.WriteLine("\nUp/Down - select, Enter - start, Esc - back");

            ConsoleKey key = Console.ReadKey(intercept: true).Key;
            if (key == ConsoleKey.Escape)
            {
                return null;
            }

            if (key == ConsoleKey.UpArrow)
            {
                selected = (selected + maps.Count - 1) % maps.Count;
            }
            else if (key == ConsoleKey.DownArrow)
            {
                selected = (selected + 1) % maps.Count;
            }
            else if (key == ConsoleKey.Enter)
            {
                return maps[selected].FileName;
            }
        }
    }

    private static List<MapEntry> LoadMaps()
    {
        var maps = new List<MapEntry>();
        string? mapDirectory = DataPaths.FindDirectory(Path.Combine("RL_Data", "maps"));
        if (mapDirectory is null)
        {
            return maps;
        }

        foreach (string file in Directory.EnumerateFiles(mapDirectory, "*.txt"))
        {
            string stem = Path.GetFileNameWithoutExtension(file);
            if (stem.Length < 5 || stem[0] != '[' || stem[2] != ']' || stem[3] != '-')
            {
                continue;
            }

            char difficulty = stem[1];
            if (difficulty is not ('E' or 'M' or 'H'))
            {
                continue;
            }

            string name = stem[4..];
            if (name.Length > 0)
            {
                maps.Add(new MapEntry(Path.GetFileName(file), name, difficulty));
            }
        }

        return maps
            .OrderBy(map => DifficultyOrder(map.Difficulty))
            .ThenBy(map => map.Name)
            .ToList();
    }
}
