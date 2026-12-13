#include "luhnatic.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int test_validate(void) {
  typedef struct {
    char *arg;
    int expected_val;
  } validate_test_case_t;

  validate_test_case_t validate_test_cases[] = {
    {"Gobbledygook", BAD_INPUT},
    {"-8901", BAD_INPUT},
    {"9081091", 0},
    {"921694979582", 0},
    {"79927398713", 1},
    {"894490064447347054", 1},
  };

  int num_validate_test_cases = sizeof(validate_test_cases) / sizeof(validate_test_cases[0]);
  int num_failures = 0;

  printf("=== validate() tests ===\n");

  for (int i = 0; i < num_validate_test_cases; i++) {
    validate_test_case_t test_case = validate_test_cases[i];

    char *arg = test_case.arg;
    int expected_val = test_case.expected_val;

    int result = validate(arg);

    if (result == expected_val) {
      printf("  [PASS] case %d: \"%s\"\n", i, arg);
    } else {
      printf("  [FAIL] case %d: \"%s\" (expected %d, got %d)\n", i, arg, expected_val, result);
      num_failures++;
    }
  }

  printf("validate(): %d/%d passed\n\n",
         num_validate_test_cases - num_failures,
         num_validate_test_cases);

  return num_failures;
}

static int test_generate(void) {
  typedef struct {
    long arg;
    int expected_val;
  } generate_test_case_t;

  generate_test_case_t generate_test_cases[] = {
    {-8901, BAD_INPUT},
    {0, BAD_INPUT},
    {1, SUCCESS},
    {8901, SUCCESS},
    {16873, SUCCESS},
  };

  int num_generate_test_cases = sizeof(generate_test_cases) / sizeof(generate_test_cases[0]);
  int num_failures = 0;

  printf("=== generate() tests ===\n");

  for (int i = 0; i < num_generate_test_cases; i++) {
    FILE *fp = tmpfile(); /* creates a temporary file that will be deleted when done */
    if (!fp) {
      printf("  [FAIL] case %d: unable to create temporary file\n", i);
      num_failures++;
      continue;
    }
    generate_test_case_t test_case = generate_test_cases[i];

    long arg = test_case.arg;
    int expected_val = test_case.expected_val;

    int result = generate(arg, fp);

    if (result == expected_val) {
      if (result == SUCCESS) {
        int buf_size = ftell(fp);

        char *output = malloc(buf_size);
        if (!output) {
          printf("  [FAIL] case %d: unable to allocate memory\n", i);
          num_failures++;

          fclose(fp);
          fp = NULL;

          continue;
        }

        fseek(fp, 0, SEEK_SET);

        fgets(output, buf_size, fp);

        int output_len = strlen(output);

        if (output_len != arg) {
          printf("  [FAIL] case %d: len %ld (expected len %ld, got %d)\n", i, arg, arg, output_len);
          num_failures++;

          fclose(fp);
          fp = NULL;

          free(output);
          output = NULL;

          continue;
        }

        int valid = validate(output);

        if (valid != 1) {
          printf("  [FAIL] case %d: invalid Luhn number generated\n", i);
          num_failures++;
        } else {
          printf("  [PASS] case %d: len %ld\n", i, arg);
        }

        free(output);
        output = NULL;
      } else {
        printf("  [PASS] case %d: len %ld\n", i, arg);
      }
    } else {
      printf("  [FAIL] case %d: len %ld (expected %d, got %d)\n", i, arg, expected_val, result);
      num_failures++;
    }

    fclose(fp);
    fp = NULL;
  }

  printf("generate(): %d/%d passed\n\n",
         num_generate_test_cases - num_failures,
         num_generate_test_cases);

  return num_failures;
}

int main(void) {
  int num_failures = 0;

  num_failures += test_validate();
  num_failures += test_generate();

  if (num_failures == 0) {
    printf("ALL TESTS PASSED\n");
    return 0;
  } else {
    printf("%d TESTS FAILED\n", num_failures);
    return 1;
  }
}
