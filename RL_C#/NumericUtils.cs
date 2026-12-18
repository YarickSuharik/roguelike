using System.Numerics;

namespace RL;

public static class NumericUtils
{
    // Пример недопустимого вызова (не компилируется из-за ограничения where T : INumber<T>):
    // NumericUtils.SumValues(new List<string> { "a", "b" });

    public static T SumValues<T>(IEnumerable<T> values) where T : INumber<T>
    {
        T result = T.Zero;

        foreach (T value in values)
        {
            result += value;
        }

        return result;
    }

    public static T SumValues<T>(ReadOnlySpan<T> values) where T : INumber<T>
    {
        T result = T.Zero;

        foreach (T value in values)
        {
            result += value;
        }

        return result;
    }
}