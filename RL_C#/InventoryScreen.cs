namespace RL;

public static class InventoryScreen
{
    public static void Show(Character character, bool allowEditing = true)
    {
        const int visibleItems = 10;
        int selected = 0;
        int offset = 0;

        Ui.FlushInput();

        while (true)
        {
            List<Item> items = character.Inventory.Items;

            Ui.ClearScreen();
            Console.WriteLine($"HP: {character.Hp}/{character.MaxHp}  HP_regen: {character.HpRegen}  " +
                              $"DMG: {character.Damage}  Armor: {character.Armor}  " +
                              $"AP: {character.ActionPoints}/{character.MaxActionPoints}  " +
                              $"Escape: {character.EscapeChance}%  Steps: {character.Steps}\n");

            PrintSlot(1, "Weapon", character.Inventory.Weapon);
            PrintSlot(2, "Armor", character.Inventory.Armor);
            for (int i = 0; i < 4; i++)
            {
                PrintSlot(3 + i, "Artifact", character.Inventory.GetArtifact(i));
            }

            Console.WriteLine("------------------------");

            if (items.Count == 0)
            {
                Console.WriteLine("Storage is empty");
            }
            else
            {
                selected = Math.Clamp(selected, 0, items.Count - 1);
                if (selected < offset)
                {
                    offset = selected;
                }
                else if (selected >= offset + visibleItems)
                {
                    offset = selected - visibleItems + 1;
                }

                int end = Math.Min(items.Count, offset + visibleItems);
                for (int i = offset; i < end; i++)
                {
                    Console.WriteLine(
                        $"{Ui.SelectionMarker(i == selected, allowEditing && character.CanEquipItem(i))} {items[i].Name}");
                }
            }

            Console.WriteLine(allowEditing
                ? "\nUp/Down - select, Enter - equip, 1-6 - unequip, Esc - close"
                : "\nUp/Down - select, Esc - close");

            ConsoleKey key = Console.ReadKey(intercept: true).Key;
            if (key == ConsoleKey.Escape)
            {
                break;
            }

            if (allowEditing)
            {
                switch (key)
                {
                    case ConsoleKey.D1:
                        character.UnequipWeapon();
                        continue;
                    case ConsoleKey.D2:
                        character.UnequipArmor();
                        continue;
                    case ConsoleKey.D3:
                    case ConsoleKey.D4:
                    case ConsoleKey.D5:
                    case ConsoleKey.D6:
                        character.UnequipArtifact((int)key - (int)ConsoleKey.D3);
                        continue;
                }
            }

            if (items.Count == 0)
            {
                continue;
            }

            if (key == ConsoleKey.UpArrow)
            {
                selected = (selected + items.Count - 1) % items.Count;
            }
            else if (key == ConsoleKey.DownArrow)
            {
                selected = (selected + 1) % items.Count;
            }
            else if (allowEditing && key == ConsoleKey.Enter)
            {
                character.EquipItem(selected);
            }
        }
    }

    private static void PrintSlot(int number, string label, Item? item)
    {
        Console.WriteLine($"{number} - {label}: {(item is null ? "none" : item.Name)}");
    }
}
