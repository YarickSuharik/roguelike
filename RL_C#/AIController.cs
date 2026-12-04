namespace RL;

public class AIController : BaseController, IConfigurable
{
    private IMoveBehavior behavior;

    public AIController()
    {
        behavior = new RandomWalkBehavior();
        Console.WriteLine("[AIController] Constructor");
    }

    ~AIController()
    {
        Console.WriteLine("[AIController] Finalizer");
    }

    public string BehaviorName => behavior.Name;

    public override void MakeStep()
    {
        Character? character = PossessedCharacter;

        if (character is null) return;

        behavior.MakeStep(character);
    }

    public override BaseController Clone()
    {
        var copy = new AIController();
        copy.behavior = behavior.Clone();
        return copy;
    }

    public override string Describe() => $"AIController -> {BehaviorName}";

    // скрывает не виртуальный BaseController.GetTypeName()
    public new string GetTypeName() => "AIController";

    public void SetMoveBehavior(IMoveBehavior moveBehavior) =>
        behavior = moveBehavior ?? throw new ArgumentNullException(nameof(moveBehavior));
}