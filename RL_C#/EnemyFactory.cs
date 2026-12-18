namespace RL;

public sealed record EnemyTemplate(
    string Name,
    char Symbol,
    int MaxHp,
    int HpRegen,
    int Damage,
    int Armor,
    int AggressionRadius,
    int Steps);

public static class EnemyFactory
{
    private static readonly EnemyTemplate[] Templates =
    {
        new("Skeleton-Army", 'A', 50, 0, 5, 0, 3, 1),
        new("Skeleton-Gunner", 'G', 10, 1, 4, 0, 15, 1),
        new("Fire-Skeleton", 'F', 15, 0, 4, 20, 10, 1),
        new("Seven", '7', 20, 3, 4, 0, 10, 1),
        new("Shciper", 'H', 10, 1, 4, 15, 10, 1),
        new("Squirrel", 'S', 8, 2, 3, 50, 10, 3),
        new("Tragg", 'T', 30, 5, 5, 20, 5, 1)
    };

    public static EnemyTemplate? Find(char symbol) =>
        Templates.FirstOrDefault(template => template.Symbol == symbol);

    public static EnemyTemplate RandomTemplate() =>
        Templates[Random.Shared.Next(Templates.Length)];
}
