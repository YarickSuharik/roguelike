namespace RL;

public enum ItemKind
{
    Weapon,
    Armor,
    Artifact,
    Trinket,
    Treasure
}

public class Item
{
    public Item(string name, ItemKind kind)
    {
        Name = name;
        Kind = kind;
    }

    public string Name { get; }
    public ItemKind Kind { get; }
    public string TypeName => Kind.ToString();
}

public class Equipment : Item
{
    public Equipment(string name, ItemKind kind) : base(name, kind)
    {
    }

    public int MaxHpBonus { get; set; }
    public int HpRegenBonus { get; set; }
    public int DamageBonus { get; set; }
    public int ArmorBonus { get; set; }
    public int ActionPointsBonus { get; set; }
    public int EscapeChanceBonus { get; set; }
    public int StepsBonus { get; set; }
    public int AbilityActionPoints { get; private set; }
    public Action<Character, Character>? Ability { get; private set; }

    public bool HasAbility => Ability is not null;

    public void SetAbility(Action<Character, Character>? ability, int actionPoints)
    {
        Ability = ability;
        AbilityActionPoints = Math.Max(0, actionPoints);
    }

    public void ActivateAbility(Character owner, Character target)
    {
        Ability?.Invoke(owner, target);
    }
}
