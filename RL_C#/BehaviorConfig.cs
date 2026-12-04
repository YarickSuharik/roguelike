namespace RL;

public static class BehaviorConfig
{
    public const string RandomWalk = "random";
    public const string ChasePlayer = "chase";

    public static IMoveBehavior CreateBehavior(string behaviorName) => behaviorName switch
    {
        RandomWalk => new RandomWalkBehavior(),
        ChasePlayer => new ChasePlayerBehavior(),
        _ => throw new ArgumentException($"unknown behavior: {behaviorName}", nameof(behaviorName))
    };

    // работает только с интерфейсом: конкретный класс контроллера неизвестен
    public static void ApplyBehavior(IConfigurable controller, string behaviorName) =>
        controller.SetMoveBehavior(CreateBehavior(behaviorName));
}