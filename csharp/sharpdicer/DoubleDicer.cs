namespace sharpdicer
{
    public enum DoubleType { Normal, Subnormal, Zero, Infinity, NaN }

    public record struct DicedDouble(double Value, ulong Bits, ulong Sign,
                                     ulong Exponent, ulong Mantissa, DoubleType Type);

    // The engine: pure logic, no Console. Reused unchanged by the future WPF front end.
    public static class DoubleDicer
    {
        public static DicedDouble Dice(double value)
        {
            ulong bits = BitConverter.DoubleToUInt64Bits(value);

            ulong s = (bits >> 63) & 0x1;
            ulong e = (bits >> 52) & 0x7FF;
            ulong m = bits & 0xFFFFFFFFFFFFF;

            return new DicedDouble(value, bits, s, e, m, Classify(e, m));
        }

        public static DoubleType Classify(ulong e, ulong m) => (e, m) switch
        {
            (0, 0)     => DoubleType.Zero,
            (0, _)     => DoubleType.Subnormal,
            (0x7FF, 0) => DoubleType.Infinity,
            (0x7FF, _) => DoubleType.NaN,
            _          => DoubleType.Normal
        };
    }
}
