using System.Text;

namespace RL;

public static class Ui
{
    public static string SelectionMarker(bool selected, bool available = true)
    {
        if (!selected)
        {
            return "[ ]";
        }

        return available ? "[+]" : "[-]";
    }

    public static void ClearScreen()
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

    public static void FlushInput()
    {
        try
        {
            while (Console.KeyAvailable)
            {
                Console.ReadKey(intercept: true);
            }
        }
        catch (InvalidOperationException)
        {
        }
    }

    public static void WriteArt(string art)
    {
        Console.Write(art);
        if (!art.EndsWith('\n'))
        {
            Console.WriteLine();
        }
    }

    public static void Pause()
    {
        Console.WriteLine("\nPress any key to continue.");
        Console.ReadKey(intercept: true);
    }

    public static ConsoleKey ReadMenuKey()
    {
        ConsoleKeyInfo key = Console.ReadKey(intercept: true);
        return key.Key;
    }

    public static string Center(string text, int width)
    {
        if (text.Length >= width)
        {
            return text;
        }

        return new string(' ', (width - text.Length) / 2) + text;
    }

    public static string Repeat(char value, int count) => new(value, count);
}
