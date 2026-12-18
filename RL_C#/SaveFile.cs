using System.Text;

namespace RL;

public static class SaveFile
{
    private static bool CreateAndEquip(Character character, string typeName, string itemName)
    {
        Item? item = ItemFactory.CreateItemByTypeName(typeName, itemName);
        if (item is null)
        {
            return false;
        }

        character.Inventory.AddItem(item);
        return character.EquipItem(character.Inventory.Items.Count - 1);
    }

    public static void Load(Character character, bool loadStorage = true)
    {
        character.Inventory.Clear();

        string? path = DataPaths.FindSaveFile(createDirectory: false);
        if (path is null || !File.Exists(path))
        {
            return;
        }

        foreach (string rawLine in File.ReadLines(path, Encoding.UTF8))
        {
            string line = rawLine.TrimEnd('\r');
            if (line.Length == 0 || line[0] == '#')
            {
                continue;
            }

            int separator = line.IndexOf('=');
            if (separator < 0)
            {
                continue;
            }

            string key = line[..separator];
            string value = line[(separator + 1)..];
            int typeSeparator = value.IndexOf('|');
            if (typeSeparator < 0)
            {
                continue;
            }

            string typeName = value[..typeSeparator];
            string itemName = value[(typeSeparator + 1)..];

            if (key == "storage")
            {
                if (!loadStorage)
                {
                    continue;
                }

                Item? item = ItemFactory.CreateItemByTypeName(typeName, itemName);
                if (item is not null)
                {
                    character.Inventory.AddItem(item);
                }
            }
            else if (key is "weapon" or "armor" or "artifact")
            {
                CreateAndEquip(character, typeName, itemName);
            }
        }
    }

    public static void Save(
        Character character,
        Inventory storage,
        Inventory? extraStorage = null,
        bool saveEquipment = true)
    {
        string? path = DataPaths.FindSaveFile(createDirectory: true);
        if (path is null)
        {
            return;
        }

        var builder = new StringBuilder();

        void WriteItem(string key, Item? item)
        {
            if (item is not null)
            {
                builder.Append(key).Append('=').Append(item.TypeName).Append('|').Append(item.Name).Append('\n');
            }
        }

        if (saveEquipment)
        {
            WriteItem("weapon", character.Inventory.Weapon);
            WriteItem("armor", character.Inventory.Armor);
            for (int i = 0; i < 4; i++)
            {
                WriteItem("artifact", character.Inventory.GetArtifact(i));
            }
        }

        foreach (Item item in storage.Items)
        {
            WriteItem("storage", item);
        }

        if (extraStorage is not null)
        {
            foreach (Item item in extraStorage.Items)
            {
                WriteItem("storage", item);
            }
        }

        File.WriteAllText(path, builder.ToString(), new UTF8Encoding(encoderShouldEmitUTF8Identifier: false));
    }
}
