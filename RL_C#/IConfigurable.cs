namespace RL;

public interface IConfigurable
{
    string BehaviorName { get; }

    void SetMoveBehavior(IMoveBehavior behavior);
}