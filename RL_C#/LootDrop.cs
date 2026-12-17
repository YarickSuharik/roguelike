namespace RL;

public abstract record LootDrop;

public sealed record ItemDrop(string Name) : LootDrop;

public sealed record GoldDrop(int Amount) : LootDrop;