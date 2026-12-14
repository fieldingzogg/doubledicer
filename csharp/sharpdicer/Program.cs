using System.Transactions;

namespace sharpdicer
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("Double Dicer - IEEE 754 Inspector");

            List<double> inputs = new List<double>();
            string? runitback;

            do
            {
                double numerator = ReadDouble("Enter numerator: ");
                double denominator = ReadDouble("Enter denominator: ");
                inputs.Add(numerator / denominator);

                Console.Write(" More? (y/n): ");
                runitback = Console.ReadLine();
            } while (runitback?.Trim().ToLower() == "y");

            Console.WriteLine();
            foreach (double value in inputs)
            { 
                PrintReport(DoubleDicer.Dice(value));
                Console.WriteLine();

            }
        }
        static double ReadDouble(string prompt)
        {
            double value;
            Console.Write(prompt);

            while (!double.TryParse(Console.ReadLine(), out value))
            {
                Console.Write("Not a number, try again: ");
            }

            return value;
        }
        static void PrintReport(DicedDouble d)
        {
            string b = d.Bits.ToString("B64");

            Console.WriteLine(new string('-', 80));
            Console.WriteLine($" Value    : {d.Value}");
            Console.WriteLine($" Type     : {d.Type}");
            Console.WriteLine($" Hex      : 0x{d.Bits:X16}");
            Console.WriteLine($" Bits     : {b[..1]} {b[1..12]} {b[12..]}");
            Console.WriteLine($"            S {"E",-11} M");
            Console.WriteLine($" Sign     : {d.Sign}");
            Console.WriteLine($" Exponent : {d.Exponent}");
            Console.WriteLine($" Mantissa : {d.Mantissa}");
           
        }
    }
}