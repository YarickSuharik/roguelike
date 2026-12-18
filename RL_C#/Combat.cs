namespace RL;

public enum CombatResult
{
    EnemyDefeated,
    PlayerDefeated,
    Escaped
}

public static class Combat
{
    private sealed class CombatAction
    {
        public string Label { get; set; } = string.Empty;
        public bool Available { get; set; } = true;
        public Equipment? Item { get; set; }
    }

    private static readonly string[] DeathTitle =
    {
        "█   █ ████  █   █  █    ████  █████       ████  █████  ███  ████ ",
        "█   █ █   █ █   █  █    █   █ █           █   █ █     █   █ █   █",
        " █ █  █   █ █   █       ████  ████        █   █ ████  █████ █   █",
        "  █   █   █ █   █       █  █  █           █   █ █     █   █ █   █",
        "  █   ████  ████        █   █ █████       ████  █████ █   █ ████ "
    };

    private static readonly string[] FallbackEnemyArt =
    {
        "█████ █   █ █████ █   █ █   █",
        "█     ██  █ █     ██ ██ █   █",
        "████  █ █ █ ████  █ █ █  █ █ ",
        "█     █  ██ █     █   █   █  ",
        "█████ █   █ █████ █   █   █  "
    };

    private static string LoadArt(string fileName)
    {
        string? path = DataPaths.FindFile(Path.Combine("RL_Data", "Enemies", fileName));
        if (path is not null)
        {
            try
            {
                return File.ReadAllText(path);
            }
            catch (IOException)
            {
            }
        }

        return string.Join('\n', FallbackEnemyArt) + "\n";
    }

    private static List<CombatAction> BuildActions(PlayerCharacter player, List<Equipment> usedItems)
    {
        var actions = new List<CombatAction>
        {
            new() { Label = "Attack" },
            new() { Label = $"Escape ({player.EscapeChance}%)" }
        };

        void AddItem(Equipment? item)
        {
            if (item is null)
            {
                return;
            }

            bool hasAbility = item.HasAbility;
            bool used = usedItems.Contains(item);
            bool enoughAP = hasAbility && item.AbilityActionPoints <= player.ActionPoints;
            string label = item.Name;
            if (hasAbility)
            {
                label += $" ({item.AbilityActionPoints} AP)";
            }

            actions.Add(new CombatAction
            {
                Label = label,
                Available = hasAbility && enoughAP && !used,
                Item = item
            });
        }

        AddItem(player.Inventory.Weapon);
        AddItem(player.Inventory.Armor);
        for (int i = 0; i < 4; i++)
        {
            AddItem(player.Inventory.GetArtifact(i));
        }

        return actions;
    }

    private static void PrintScreen(
        string art,
        Enemy enemy,
        PlayerCharacter player,
        List<CombatAction> actions,
        int selected)
    {
        Ui.ClearScreen();
        Ui.WriteArt(art);
        Console.WriteLine();
        Console.WriteLine($"Player HP: {player.Hp}/{player.MaxHp}  HP_regen: {player.HpRegen}  " +
                          $"DMG: {player.Damage}  Armor: {player.Armor}  AP: {player.ActionPoints}/{player.MaxActionPoints}");
        Console.WriteLine($"Enemy  HP: {enemy.Hp}/{enemy.MaxHp}  HP_regen: {enemy.HpRegen}  " +
                          $"DMG: {enemy.Damage}  Armor: {enemy.Armor}  AP: {enemy.ActionPoints}/{enemy.MaxActionPoints}");
        Console.WriteLine();

        for (int i = 0; i < actions.Count; i++)
        {
            Console.WriteLine($"{Ui.SelectionMarker(i == selected, actions[i].Available)} {actions[i].Label}");
        }

        Console.WriteLine("\nUp/Down - select, Enter - confirm");
    }

    private static void ShowDeathScreen()
    {
        Ui.ClearScreen();
        foreach (string line in DeathTitle)
        {
            Console.WriteLine(line);
        }

        Console.WriteLine("\nPress any key to continue.");
        Console.ReadKey(intercept: true);
    }

    public static CombatResult Run(Enemy enemy, PlayerCharacter player)
    {
        string art = LoadArt(enemy.ArtFileName);
        Ui.FlushInput();

        while (true)
        {
            player.RestoreActionPoints();
            var usedItems = new List<Equipment>();
            int selected = 0;
            bool roundEnded = false;

            while (!roundEnded)
            {
                List<CombatAction> actions = BuildActions(player, usedItems);
                PrintScreen(art, enemy, player, actions, selected);

                ConsoleKey key = Console.ReadKey(intercept: true).Key;
                if (key == ConsoleKey.UpArrow)
                {
                    selected = (selected + actions.Count - 1) % actions.Count;
                    continue;
                }

                if (key == ConsoleKey.DownArrow)
                {
                    selected = (selected + 1) % actions.Count;
                    continue;
                }

                if (key != ConsoleKey.Enter || !actions[selected].Available)
                {
                    continue;
                }

                if (selected == 0)
                {
                    player.DealDamage(enemy);
                    roundEnded = true;
                }
                else if (selected == 1)
                {
                    if (Random.Shared.Next(100) < player.EscapeChance)
                    {
                        player.GetWorldContext()?.RefreshCamera();
                        return CombatResult.Escaped;
                    }

                    player.SetActionPoints(0);
                    roundEnded = true;
                }
                else
                {
                    Equipment? item = actions[selected].Item;
                    if (item is null)
                    {
                        continue;
                    }

                    player.SetActionPoints(player.ActionPoints - item.AbilityActionPoints);
                    usedItems.Add(item);
                    item.ActivateAbility(player, enemy);

                    if (player.Hp <= 0)
                    {
                        ShowDeathScreen();
                        return CombatResult.PlayerDefeated;
                    }

                    if (enemy.Hp <= 0)
                    {
                        player.Inventory.TransferFrom(enemy.Inventory);
                        return CombatResult.EnemyDefeated;
                    }
                }
            }

            if (player.Hp <= 0)
            {
                ShowDeathScreen();
                return CombatResult.PlayerDefeated;
            }

            if (enemy.Hp <= 0)
            {
                player.Inventory.TransferFrom(enemy.Inventory);
                return CombatResult.EnemyDefeated;
            }

            enemy.DealDamage(player);
            if (player.Hp <= 0)
            {
                ShowDeathScreen();
                return CombatResult.PlayerDefeated;
            }

            player.DealHeal();
            enemy.DealHeal();
        }
    }
}
