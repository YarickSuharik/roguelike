namespace RL;

public static class ItemFactory
{
    private sealed class ItemTemplate
    {
        public string Name { get; set; } = string.Empty;
        public ItemKind Kind { get; set; }
        public int MaxHpBonus { get; set; }
        public int HpRegenBonus { get; set; }
        public int DamageBonus { get; set; }
        public int ArmorBonus { get; set; }
        public int ActionPointsBonus { get; set; }
        public int EscapeChanceBonus { get; set; }
        public int StepsBonus { get; set; }
        public string Ability { get; set; } = string.Empty;
        public int AbilityActionPoints { get; set; }
    }

    private static List<ItemTemplate>? templates;

    private static ItemKind? KindFromFolder(string folderName) => folderName switch
    {
        "Artifacts" => ItemKind.Artifact,
        "Weapons" => ItemKind.Weapon,
        "Armors" => ItemKind.Armor,
        "Trinkets" => ItemKind.Trinket,
        "Treasures" => ItemKind.Treasure,
        _ => null
    };

    private static bool TryParseInt(string value, out int result) =>
        int.TryParse(value, out result);

    private static bool ParseItemFile(string path, ItemKind kind, out ItemTemplate item)
    {
        item = new ItemTemplate { Kind = kind };

        foreach (string rawLine in File.ReadLines(path))
        {
            string line = rawLine.TrimEnd('\r');
            int separator = line.IndexOf('=');
            if (separator < 0)
            {
                continue;
            }

            string key = line[..separator];
            string value = line[(separator + 1)..];

            if (key == "name")
            {
                item.Name = value;
            }
            else if (key == "ability")
            {
                item.Ability = value;
            }
            else
            {
                int number;
                switch (key)
                {
                    case "maxHp":
                        if (!TryParseInt(value, out number)) return false;
                        item.MaxHpBonus = number;
                        break;
                    case "hpRegen":
                        if (!TryParseInt(value, out number)) return false;
                        item.HpRegenBonus = number;
                        break;
                    case "damage":
                        if (!TryParseInt(value, out number)) return false;
                        item.DamageBonus = number;
                        break;
                    case "armor":
                        if (!TryParseInt(value, out number)) return false;
                        item.ArmorBonus = number;
                        break;
                    case "actionPoints":
                        if (!TryParseInt(value, out number)) return false;
                        item.ActionPointsBonus = number;
                        break;
                    case "escapeChance":
                        if (!TryParseInt(value, out number)) return false;
                        item.EscapeChanceBonus = number;
                        break;
                    case "steps":
                        if (!TryParseInt(value, out number)) return false;
                        item.StepsBonus = number;
                        break;
                    case "abilityAP":
                        if (!TryParseInt(value, out number)) return false;
                        item.AbilityActionPoints = number;
                        break;
                }
            }
        }

        return !string.IsNullOrEmpty(item.Name);
    }

    private static List<ItemTemplate> LoadTemplates()
    {
        var result = new List<ItemTemplate>();
        string? itemsDirectory = DataPaths.FindDirectory(Path.Combine("RL_Data", "Items"));
        if (itemsDirectory is null)
        {
            return result;
        }

        foreach (string categoryDirectory in Directory.EnumerateDirectories(itemsDirectory))
        {
            ItemKind? kind = KindFromFolder(Path.GetFileName(categoryDirectory));
            if (kind is null)
            {
                continue;
            }

            foreach (string file in Directory.EnumerateFiles(categoryDirectory, "*.txt"))
            {
                if (ParseItemFile(file, kind.Value, out ItemTemplate item))
                {
                    result.Add(item);
                }
            }
        }

        return result;
    }

    private static List<ItemTemplate> Templates => templates ??= LoadTemplates();

    private static Action<Character, Character>? CreateAbility(string abilityId) => abilityId switch
    {
        "bomb" => (_, target) => target.SetHp(target.Hp - 5.0f),
        "dragonSlayer" => (_, target) => target.SetHp(target.Hp - 10.0f),
        "devouringArmor" => (owner, target) =>
        {
            owner.SetHp(owner.Hp - 10.0f);
            target.SetHp(target.Hp - 15.0f);
        },
        _ => null
    };

    private static Item CreateItem(ItemTemplate template)
    {
        if (template.Kind is ItemKind.Weapon or ItemKind.Armor or ItemKind.Artifact)
        {
            var equipment = new Equipment(template.Name, template.Kind)
            {
                MaxHpBonus = template.MaxHpBonus,
                HpRegenBonus = template.HpRegenBonus,
                DamageBonus = template.DamageBonus,
                ArmorBonus = template.ArmorBonus,
                ActionPointsBonus = template.ActionPointsBonus,
                EscapeChanceBonus = template.EscapeChanceBonus,
                StepsBonus = template.StepsBonus
            };
            equipment.SetAbility(CreateAbility(template.Ability), template.AbilityActionPoints);
            return equipment;
        }

        return new Item(template.Name, template.Kind);
    }

    public static Item CreateRandomItem()
    {
        if (Templates.Count == 0)
        {
            return new Item("Золото", ItemKind.Treasure);
        }

        return CreateItem(Templates[Random.Shared.Next(Templates.Count)]);
    }

    public static void FillWithRandomItems(Inventory inventory)
    {
        int roll = Random.Shared.Next(100);
        int count = roll < 60 ? 1 : roll < 90 ? 2 : 3;

        for (int i = 0; i < count; i++)
        {
            inventory.AddItem(CreateRandomItem());
        }
    }

    public static Item? CreateItemByTypeName(string typeName, string itemName)
    {
        foreach (ItemTemplate template in Templates)
        {
            if (template.Kind.ToString() == typeName && template.Name == itemName)
            {
                return CreateItem(template);
            }
        }

        return typeName switch
        {
            "Weapon" => new Equipment(itemName, ItemKind.Weapon),
            "Armor" => new Equipment(itemName, ItemKind.Armor),
            "Artifact" => new Equipment(itemName, ItemKind.Artifact),
            "Trinket" => new Item(itemName, ItemKind.Trinket),
            "Treasure" => new Item(itemName, ItemKind.Treasure),
            _ => null
        };
    }
}
