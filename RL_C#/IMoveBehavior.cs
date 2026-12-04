namespace RL;

public interface IMoveBehavior
{
    string Name { get; }

    bool MakeStep(Character character);

    IMoveBehavior Clone();
}