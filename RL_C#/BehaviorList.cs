namespace RL;

public sealed class BehaviorList<T> where T : IMoveBehavior
{
    private readonly List<T> behaviors = new();

    public int Count => behaviors.Count;

    public void Add(T behavior)
    {
        if (behavior is not null)
        {
            behaviors.Add(behavior);
        }
    }

    public string NameAt(int index) => behaviors[index].Name;

    // U задаётся явно при вызове, например list.CountOf<RandomWalkBehavior>()
    public int CountOf<U>() where U : class =>
        behaviors.Count(behavior => behavior is U);
}