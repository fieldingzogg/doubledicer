# Double Dicer

An IEEE 754 `double` inspector, built in C, then C++, then C#.

Double Dicer takes the 64 raw bits of a `double`, splits them into the **sign**, **exponent** and **mantissa** fields, and classifies the value as **normal**, **subnormal**, **zero**, **infinity** or **NaN**.

I'm writing the same project in several languages so I can learn each one through it.

| Folder | Version | Highlights |
|---|---|---|
| [`c/`](c/) | C | `memcpy` bit extraction, manual classification, value reconstruction, round-trip test |
| [`cpp/`](cpp/) | C++ | Class-based design, `std::vector` for multiple inputs |
| [`csharp/`](csharp/) | C# | Engine kept separate from the front end, `TryParse` input checking, switch-expression classification |

---

## Example output (C version)

https://github.com/user-attachments/assets/5f740430-ec48-4d00-90bd-cbcbec45cb38

---

## C version

Uses raw memory access (`memcpy`) and bitwise operations to decode the fields, then follows the matching reconstruction algorithm for the classification to rebuild the value by hand.

Build and run from the repo root:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 c/doubledicer.c -o doubledicer -lm
./doubledicer
```

Run the reconstruction round-trip test:

```bash
gcc -std=c11 c/tests/test_reconstruct.c -o test_reconstruct -lm && ./test_reconstruct
```

## C++ version

The C logic restructured into a class (`DoubleofIntrigue`) with private helpers and a public `run()`, plus a `std::vector` so you can inspect several values in one run.

```bash
g++ -Wall -std=c++17 cpp/doubledicer.cpp -o doubledicer_cpp
./doubledicer_cpp
```

## C# version

Open `csharp/sharpdicer.sln` in Visual Studio and press Run. It needs .NET 8 or newer.

**Design**
- **Engine** (`DoubleDicer.cs`): pure logic with no console code. It gets the bits with `BitConverter`, extracts the fields with shifts and masks, and classifies with a switch expression.
- **Front end** (`Program.cs`): input and display only.

Keeping the two separate lets the engine be reused unchanged in the planned WPF version.

**Features**
- Values entered as numerator/denominator, so 1/0 and 0/0 give infinity and NaN
- `double.TryParse` input checking, so bad input asks again instead of crashing
- Several values per session, stored in a `List<double>`
- Shows the raw bits split into S / E / M, hex, and each field's value

---

## Concepts demonstrated

- IEEE 754 floating-point representation
- Low-level memory representation
- Bitwise operations and bit masking
- Handling numerical edge cases (subnormals, ±0, ±∞, NaN)
- Porting one program across C, C++ and C#

## Roadmap

- [x] C version
- [x] C++ version
- [x] C# console version
- [ ] WPF GUI version
- [ ] FlaUI UI-automation test suite
- [ ] Single-precision `float` analysis
