using LootList = System.Collections.Generic.List<string>;

namespace RL;

public class Skeleton : Character, IComparable<Skeleton>
{
    private static int createdCount;

    private LootList loot;
    private Func<Skeleton, string>? behavior;

    public Skeleton(string name, Position startPosition, World? worldContext, char symbol, LootList? loot = null)
        : base(name, startPosition, worldContext, symbol)
    {
        this.loot = loot ?? new LootList();
        InventoryNumber = ++createdCount;
        Console.WriteLine($"[Skeleton] Constructor: {Name}");
    }

    public static int GetCreatedCount() => createdCount;

    public int InventoryNumber { get; }

    // доступно только коду той же сборки, как аналог дружественного доступа
    internal string LootSnapshot => string.Join(' ', loot);

    public string GetLoot() => string.Join(' ', loot);

    public string GetFirstLoot() => loot.Count > 0 ? loot[0] : string.Empty;

    public bool HasLoot(string item) => loot.Any(entry => entry.Contains(item, StringComparison.Ordinal));

    public bool LootEquals(string expected) => GetLoot() == expected;

    public Skeleton AddLoot(string item)
    {
        loot.Add(item);
        return this;
    }

    public void TakeLootFrom(Skeleton source)
    {
        if (ReferenceEquals(this, source))
        {
            throw new LootTransferException($"cannot take loot from itself: {Name}");
        }

        if (source.GetLoot().Length == 0)
        {
            throw new LootTransferException($"nothing to take from {source.Name}");
        }

        AddLoot(source.GetLoot());
    }

    public int CompareTo(Skeleton? other)
    {
        if (other is null) return 1;

        return string.Compare(GetLoot(), other.GetLoot(), StringComparison.Ordinal);
    }

    public void ShareLootWith(Skeleton other) => other.TakeLootFrom(this);

    public void SetBehavior(Func<Skeleton, string> newBehavior) => behavior = newBehavior;

    public string Act() => behavior is null ? "idle" : behavior(this);

    public override Character ShallowCopy() => (Skeleton)MemberwiseClone();

    // глубокий клон: свой список лута и свой контроллер
    public override Character Clone()
    {
        var copy = (Skeleton)MemberwiseClone();
        copy.loot = new LootList(loot);
        copy.SetController(Controller?.Clone());
        return copy;
    }

    public override bool Equals(object? obj) => obj is Skeleton other && GetLoot() == other.GetLoot();

    public override int GetHashCode() => StringComparer.Ordinal.GetHashCode(GetLoot());

    public static bool operator ==(Skeleton? left, Skeleton? right)
    {
        if (ReferenceEquals(left, right)) return true;
        if (left is null || right is null) return false;
        return left.Equals(right);
    }

    public static bool operator !=(Skeleton? left, Skeleton? right) => !(left == right);

    public override void OnSpawned()
    {
        SetController(new AIController());
    }
}