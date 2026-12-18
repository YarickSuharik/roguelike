using System.Text;

namespace RL;

public static class Program
{
    public static void Main(string[] args)
    {
        try
        {
            Console.OutputEncoding = Encoding.UTF8;
        }
        catch (IOException)
        {
        }

        while (true)
        {
            var profile = new PlayerCharacter("Hero", new Position(0, 0), null, '@');
            SaveFile.Load(profile);
            profile.RestoreHp();

            MainMenuResult result = Menu.ShowMainMenu();
            if (result == MainMenuResult.Exit)
            {
                break;
            }

            if (result == MainMenuResult.CheckStorage)
            {
                InventoryScreen.Show(profile, allowEditing: false);
                continue;
            }

            InventoryScreen.Show(profile);
            SaveFile.Save(profile, profile.Inventory);

            string? mapFile = Menu.ShowMapSelection();
            if (mapFile is null)
            {
                continue;
            }

            var world = new World();
            if (!world.InitializeMap(mapFile))
            {
                Console.WriteLine("Failed to load map data.");
                Console.ReadKey(intercept: true);
                continue;
            }

            PlayerCharacter? player = world.Player;
            if (player is null)
            {
                continue;
            }

            SaveFile.Load(player, loadStorage: false);
            player.RestoreHp();
            world.RunGame();

            if (world.WasExtracted())
            {
                SaveFile.Save(player, profile.Inventory, player.Inventory);
            }
            else if (player.IsDead())
            {
                SaveFile.Save(profile, profile.Inventory, null, saveEquipment: false);
            }
        }
    }
}
