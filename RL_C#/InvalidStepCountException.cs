namespace RL;

public sealed class InvalidStepCountException : Exception
{
    public InvalidStepCountException(string message) : base(message) { }
}