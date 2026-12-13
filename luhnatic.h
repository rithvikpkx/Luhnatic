#ifndef LUHNATIC_H
#define LUHNATIC_H

#include <stdbool.h>
#include <stdio.h>

#define VALID (1)
#define INVALID (0)

#define BAD_INPUT (-1)

#define SUCCESS (0)
#define FAILURE (1)

// Function Declarations

/**
 * Validates a number against Luhn's Algorithm.
 * Digits are processed right to left. Every second digit is doubled,
 * and doubled products that are two digits have the sum of those digits summed.
 *
 * The number is valid if the resulting sum of digits is divisible by 10.
 *
 * @brief Validates the given num string using Luhn's Algorithm
 *
 * @param num_str String of num to be validated
 * @return 1 if valid Luhn num, 0 if invalid Luhn num, and -1 if bad input
 * string @p num_string
 */
int validate(char *num_str);

/**
 * Generates a valid Luhn number of the desired length.
 * Uses random numbers so same size doesn't always generate same number.
 * Known issue with randomness. It's weak randomness since it's seeded on current time, so quick
 * successive calls will generate the same output.
 *
 * @brief Randomly generates valid Luhn number of desired size
 * @param len The length of the desired valid Luhn number
 * @param fp The file pointer to print generated number to
 * @return BAD_INPUT (-1) if bad input, FAILURE (1) if memory allocation fails, or SUCCESS (0) if
 * successfully generated a valid Luhn number of length len
 */
int generate(long len, FILE *fp);

/**
 * Writes the full explanation/process of Luhn's Algorithm
 * given a num string to a passed in file stream.
 *
 * @param num_str String of num to be validated
 * @param fp File pointer to output file
 * @param is_valid bool pointer that is set to valid or not (may be null)
 * @return 0 on success, 1 on failure, -1 on bad input
 */
int explain(char *num_str, FILE *fp, bool *is_valid);

#endif
