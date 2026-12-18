namespace RL;

public class Inventory
{
    private readonly Equipment?[] artifacts = new Equipment?[4];

    public Equipment? Weapon { get; private set; }
    public Equipment? Armor { get; private set; }
    public List<Item> Items { get; } = new();

    public Equipment? GetArtifact(int index) =>
        index >= 0 && index < artifacts.Length ? artifacts[index] : null;

    public void AddItem(Item item) => Items.Add(item);

    public void Clear()
    {
        Weapon = null;
        Armor = null;
        Array.Clear(artifacts);
        Items.Clear();
    }

    public bool CanEquipItem(int index)
    {
        if (index < 0 || index >= Items.Count || Items[index] is not Equipment equipment)
        {
            return false;
        }

        if (equipment.Kind is ItemKind.Weapon or ItemKind.Armor)
        {
            return true;
        }

        return equipment.Kind == ItemKind.Artifact && artifacts.Any(slot => slot is null);
    }

    public bool EquipItem(int index, Character owner)
    {
        if (index < 0 || index >= Items.Count || Items[index] is not Equipment equipment)
        {
            return false;
        }

        Items.RemoveAt(index);

        if (equipment.Kind == ItemKind.Weapon)
        {
            if (Weapon is not null)
            {
                owner.RemoveItemBonuses(Weapon);
                Items.Add(Weapon);
            }

            Weapon = equipment;
            owner.AddItemBonuses(equipment);
            return true;
        }

        if (equipment.Kind == ItemKind.Armor)
        {
            if (Armor is not null)
            {
                owner.RemoveItemBonuses(Armor);
                Items.Add(Armor);
            }

            Armor = equipment;
            owner.AddItemBonuses(equipment);
            return true;
        }

        if (equipment.Kind == ItemKind.Artifact)
        {
            for (int i = 0; i < artifacts.Length; i++)
            {
                if (artifacts[i] is null)
                {
                    artifacts[i] = equipment;
                    owner.AddItemBonuses(equipment);
                    return true;
                }
            }
        }

        Items.Insert(Math.Min(index, Items.Count), equipment);
        return false;
    }

    public bool UnequipWeapon(Character owner)
    {
        if (Weapon is null)
        {
            return false;
        }

        owner.RemoveItemBonuses(Weapon);
        Items.Add(Weapon);
        Weapon = null;
        return true;
    }

    public bool UnequipArmor(Character owner)
    {
        if (Armor is null)
        {
            return false;
        }

        owner.RemoveItemBonuses(Armor);
        Items.Add(Armor);
        Armor = null;
        return true;
    }

    public bool UnequipArtifact(int index, Character owner)
    {
        if (index < 0 || index >= artifacts.Length || artifacts[index] is null)
        {
            return false;
        }

        Equipment item = artifacts[index]!;
        owner.RemoveItemBonuses(item);
        Items.Add(item);
        artifacts[index] = null;
        return true;
    }

    public void TransferFrom(Inventory other)
    {
        if (ReferenceEquals(this, other))
        {
            return;
        }

        if (other.Weapon is not null)
        {
            Items.Add(other.Weapon);
        }

        if (other.Armor is not null)
        {
            Items.Add(other.Armor);
        }

        for (int i = 0; i < other.artifacts.Length; i++)
        {
            if (other.artifacts[i] is not null)
            {
                Items.Add(other.artifacts[i]!);
            }
        }

        Items.AddRange(other.Items);
        other.Clear();
    }
}
