namespace RL;

public static class DataPaths
{
    public static string? FindDirectory(string relativePath)
    {
        string[] starts = { AppContext.BaseDirectory, Environment.CurrentDirectory };

        foreach (string start in starts)
        {
            DirectoryInfo? directory = new DirectoryInfo(start);
            for (int depth = 0; depth < 6 && directory is not null; depth++)
            {
                string candidate = Path.Combine(directory.FullName, relativePath);
                if (Directory.Exists(candidate))
                {
                    return candidate;
                }

                directory = directory.Parent;
            }
        }

        return null;
    }

    public static string? FindFile(string relativePath)
    {
        string[] starts = { AppContext.BaseDirectory, Environment.CurrentDirectory };

        foreach (string start in starts)
        {
            DirectoryInfo? directory = new DirectoryInfo(start);
            for (int depth = 0; depth < 6 && directory is not null; depth++)
            {
                string candidate = Path.Combine(directory.FullName, relativePath);
                if (File.Exists(candidate))
                {
                    return candidate;
                }

                directory = directory.Parent;
            }
        }

        return null;
    }

    public static string? FindSaveFile(bool createDirectory)
    {
        string? savesDirectory = FindDirectory(Path.Combine("RL_Data", "saves"));
        if (savesDirectory is not null)
        {
            return Path.Combine(savesDirectory, "save.txt");
        }

        if (!createDirectory)
        {
            return null;
        }

        string fallback = Path.Combine(AppContext.BaseDirectory, "RL_Data", "saves");
        Directory.CreateDirectory(fallback);
        return Path.Combine(fallback, "save.txt");
    }
}
