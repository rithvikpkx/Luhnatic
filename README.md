# Luhnatic

## Topics

`C` · `Luhn Algorithm` · `Checksums` · `CLI` · `Input Validation` · `String Processing` · `Modular Arithmetic` · `Command-Line Tools`

> [!NOTE]
> No AI was used in the making of this project, from all the code to this README. This is premium, pure, artisanal, handcrafted, handwritten goodness :)

---

> **Summary:** Luhnatic is a small C project for exploring the **Luhn algorithm**, which is used to validate credit card numbers. I built it as a simple way to understand how the algorithm works and play around with generating and validating test card numbers.

The article that started it all: [Luhn's Algorithm Stripe Article](https://stripe.com/resources/more/how-to-use-the-luhn-algorithm-a-guide-in-applications-for-businesses)

## Installation

Requires a C17 compiler and `make`.

```bash
$ git clone https://github.com/rithvikpkx/Luhnatic.git
$ cd Luhnatic
$ sudo make install     # installs to /usr/local/bin
```

It can be uninstalled by running:

```bash
$ sudo make uninstall
```

## Functionality / Usage

Luhnatic is a small CLI and library written in C.

The CLI has three basic operations:

- `validate` --> checks whether the passed in number satisfies the Luhn checksum

  ```bash
  $ ./luhnatic validate 79927398713
  VALID LUHN NUM: 79927398713

  $ ./luhnatic validate 4552720412345678
  INVALID LUHN NUM: 4552720412345678
  ```

- `generate` --> generates a number of the given length with valid Luhn digits

  ```bash
  $ ./luhnatic generate 5
  65268

  $ ./luhnatic generate 5
  54304

  $ ./luhnatic generate 8
  48135982
  ```

- `explain` --> shows how the checksum is calculated for a given number in detail

  ```bash
  $ ./luhnatic explain 703
  Number: 703
  Start running sum at 0: sum(0)
  Start from the rightmost digit and move leftward

  ---
  Current Digit: 3
  Non Double Digit
  Add to sum: sum(3) = sum(0) + digit(3)
  ---
  Current Digit: 0
  Double Digit
  Double: digit(0) * 2 = 0
  Single Digit Product
  Add to sum: sum(3) = sum(3) + summed digits(0)
  ---
  Current Digit: 7
  Non Double Digit
  Add to sum: sum(10) = sum(3) + digit(7)
  ---
  Final Sum: 10
  sum(10) % 10 == 0
  VALID LUHN NUMBER

  $ ./luhnatic explain 415
  Number: 415
  Start running sum at 0: sum(0)
  Start from the rightmost digit and move leftward

  ---
  Current Digit: 5
  Non Double Digit
  Add to sum: sum(5) = sum(0) + digit(5)
  ---
  Current Digit: 1
  Double Digit
  Double: digit(1) * 2 = 2
  Single Digit Product
  Add to sum: sum(7) = sum(5) + summed digits(2)
  ---
  Current Digit: 4
  Non Double Digit
  Add to sum: sum(11) = sum(7) + digit(4)
  ---
  Final Sum: 11
  sum(11) % 10 != 0
  INVALID LUHN NUMBER
  ```

## Why did I build this?

Whenever I typed in a random number into credit card fields, I always wondered how they were able to immediately invalidate it.
After a bit of research I found out about Luhn's Algorithm and I wanted to build a cool little tool for fun.

**So, in short, I made it for fun!**
