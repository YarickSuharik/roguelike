namespace RL;

public class Character : Actor
{
    public Character(string name, Position startPosition, World? worldContext, char symbol)
        : base(name, startPosition, worldContext, symbol)
    {
    }

    public Inventory Inventory { get; } = new();
    public BaseController? Controller { get; private set; }

    public int MaxHp { get; private set; } = 10;
    public float Hp { get; private set; } = 10;
    public int HpRegen { get; private set; } = 1;
    public int Damage { get; private set; } = 2;
    public int Armor { get; private set; }
    public int MaxActionPoints { get; private set; } = 1;
    public int ActionPoints { get; private set; } = 1;
    public int EscapeChance { get; private set; } = 20;
    public int Steps { get; private set; } = 1;

    public void SetController(BaseController? controller)
    {
        Controller = controller;
        controller?.Possess(this);
    }

    public void SetMaxHp(int value) => MaxHp = Math.Max(1, value);
    public void SetHp(float value) => Hp = Math.Clamp(value, 0.0f, MaxHp);
    public void SetHpRegen(int value) => HpRegen = Math.Max(0, value);
    public void SetDamage(int value) => Damage = Math.Max(0, value);
    public void SetArmor(int value) => Armor = Math.Clamp(value, 0, 100);
    public void SetActionPoints(int value) => ActionPoints = Math.Clamp(value, 0, MaxActionPoints);
    public void RestoreActionPoints() => ActionPoints = MaxActionPoints;
    public void SetEscapeChance(int value) => EscapeChance = Math.Clamp(value, 0, 100);
    public void SetSteps(int value) => Steps = Math.Max(1, value);

    public float DealDamage(Character target)
    {
        float damage = Math.Max(0.0f, Damage * (1.0f - target.Armor / 100.0f));
        target.SetHp(target.Hp - damage);
        return damage;
    }

    public void DealHeal() => SetHp(Hp + HpRegen);
    public void RestoreHp() => SetHp(MaxHp);

    public void AddItemBonuses(Equipment equipment)
    {
        MaxHp = Math.Max(1, MaxHp + equipment.MaxHpBonus);
        HpRegen += equipment.HpRegenBonus;
        Damage += equipment.DamageBonus;
        Armor = Math.Clamp(Armor + equipment.ArmorBonus, 0, 100);
        MaxActionPoints = Math.Max(0, MaxActionPoints + equipment.ActionPointsBonus);
        ActionPoints = Math.Clamp(ActionPoints + equipment.ActionPointsBonus, 0, MaxActionPoints);
        EscapeChance = Math.Clamp(EscapeChance + equipment.EscapeChanceBonus, 0, 100);
        Steps = Math.Max(1, Steps + equipment.StepsBonus);
        SetHp(Hp);
    }

    public void RemoveItemBonuses(Equipment equipment)
    {
        MaxHp = Math.Max(1, MaxHp - equipment.MaxHpBonus);
        HpRegen -= equipment.HpRegenBonus;
        Damage -= equipment.DamageBonus;
        Armor = Math.Clamp(Armor - equipment.ArmorBonus, 0, 100);
        MaxActionPoints = Math.Max(0, MaxActionPoints - equipment.ActionPointsBonus);
        ActionPoints = Math.Clamp(ActionPoints - equipment.ActionPointsBonus, 0, MaxActionPoints);
        EscapeChance = Math.Clamp(EscapeChance - equipment.EscapeChanceBonus, 0, 100);
        Steps = Math.Max(1, Steps - equipment.StepsBonus);
        SetHp(Hp);
    }

    public bool EquipItem(int index) => Inventory.EquipItem(index, this);
    public bool UnequipWeapon() => Inventory.UnequipWeapon(this);
    public bool UnequipArmor() => Inventory.UnequipArmor(this);
    public bool UnequipArtifact(int index) => Inventory.UnequipArtifact(index, this);
    public bool CanEquipItem(int index) => Inventory.CanEquipItem(index);

    public virtual bool IsDead() => false;

    public bool MoveRelative(int dx, int dy)
    {
        if (WorldContext is null)
        {
            return false;
        }

        return SetActorLocation(new Position(Location.X + dx, Location.Y + dy));
    }
}
