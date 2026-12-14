namespace RL;

internal static class SkeletonFormatter
{
    public static string Format(Skeleton skeleton) =>
        $"Skeleton {skeleton.Name} #{skeleton.InventoryNumber} [{skeleton.Symbol}] loot: {skeleton.LootSnapshot}";
}