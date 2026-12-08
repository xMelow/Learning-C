/*
* ===========================================================================
 *  BEEJ'S GUIDE TO C — CHECKPOINT EXAM: CHAPTERS 2-7
 *  (Hello World, Variables & Statements, Functions, Pointers, Arrays, Strings)
 * ===========================================================================
 *
 *  HOW TO USE
 *  ----------
 *  1. Fill in every function marked TODO. Each one says what it must do,
 *     and the tests at the bottom show the exact expected results.
 *  2. Remove the placeholder lines in a function when you implement it:
 *        (void)x;        <- only exists to silence "unused parameter" warnings
 *        return -999;    <- placeholder "not done yet" value
 *  3. Compile and run:
 *
 *       gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined exam_ch2-7.c -o exam
 *       ./exam          (run all parts)
 *       ./exam 3        (run only part 3)
 *
 *     On Windows without WSL, drop the "-fsanitize=..." part (MinGW doesn't
 *     support it). Using WSL is recommended so you get the sanitizer.
 *
 *  RULES
 *  -----
 *  - Only use what you've read so far: NO <string.h>, NO <ctype.h>,
 *    NO malloc, NO structs. Write everything yourself.
 *  - You may add your own helper functions (e.g. reuse swap() elsewhere).
 *  - Do NOT edit anything below the "TEST HARNESS" line. Reading it after
 *    you're done is fine, and good practice.
 *  - If the program crashes with an AddressSanitizer / runtime error report,
 *    your code touched memory it shouldn't have. The report shows the line.
 *  - Part 5 is a pen-and-paper part: answer WITHOUT running the code.
 *
 *  SCORING: 100% = you're ready for chapter 8 (structs).
 * ===========================================================================
*/

#include <stdio.h>

/* ===========================================================================
 *  PART 1 — POINTERS
 * ===========================================================================
 */

/* 1.1  Swap the values a and b point to.
 *      int x = 1, y = 2;  swap(&x, &y);  -> x == 2, y == 1                  */
void swap(int *a, int *b)
{
    int c = *a;
    *a = *b; 
    *b = c;
}

/* 1.2  Store a / b in *quot and a % b in *rem (b is never 0).
 *      divmod(17, 5, &q, &r)  -> q == 3, r == 2
 *      Note: one test uses a negative number. Just use / and %, and the
 *      test will show you what C does with negatives.                       */
void divmod(int a, int b, int *quot, int *rem)
{
    *quot = a / b;
    *rem = a % b;
}

/* 1.3  Find the smallest and largest value in arr (len >= 1) and store
 *      them in *min and *max.                                               */
void min_max(int arr[], int len, int *min, int *max)
{
    *min = arr[0];
    *max = arr[0];

    for (int i = 1; i < len; i++)
    {
        if (arr[i] < *min)
            *min = arr[i];

        if (arr[i] > *max)
            *max = arr[i];
    }
}

/* 1.4  Change the value *value points to so it stays within [low, high].
 *      v = 15; clamp(&v, 0, 10) -> v == 10
 *      v = -3; clamp(&v, 0, 10) -> v == 0
 *      v = 5;  clamp(&v, 0, 10) -> v == 5                                   */
void clamp(int *value, int low, int high)
{
    if (*value < low)
        *value = low;
    if (*value > high)
        *value = high;
}

/* 1.5  Return a POINTER to the first element in arr equal to target,
 *      or NULL if it isn't there.
 *      Hint: &arr[i] is the address of element i.                           */
int *find_first(int arr[], int len, int target)
{
    for (int i = 0; i < len; i++)
        if (arr[i] == target)
            return &arr[i];

    return NULL;
}

/* 1.6  Rearrange the three values so that *a <= *b <= *c.
 *      Hint: you already wrote swap().                                      */
void sort3(int *a, int *b, int *c)
{
    if (*c < *a) 
        swap(a, c);
    if (*b < *a)
        swap(a, b);
    if (*c < *b)
        swap(b, c);
}

/* ===========================================================================
 *  PART 2 — ARRAYS
 * ===========================================================================
 */

/* 2.1  Return the sum of all elements. Empty array (len 0) -> 0.            */
int array_sum(int arr[], int len)
{
    int result = 0;

    for (int i = 0; i < len; i++)
        result += arr[i];
    
    return result;
}

/* 2.2  Return the average as a double (len >= 1).
 *      {1, 2, 3, 4} -> 2.5   (careful: int / int gives an int!)             */
double array_average(int arr[], int len)
{
    double result = 0;

    for (int i = 0; i < len; i++)
        result += arr[i];

    return result / len;
}

/* 2.3  Return how many times value appears in arr.                          */
int count_occurrences(int arr[], int len, int value)
{
    int result = 0;

    for (int i = 0; i < len; i++)
        if (arr[i] == value)
            result++;

    return result;
}

/* 2.4  Reverse the array IN PLACE (no second array).
 *      {1, 2, 3, 4, 5} -> {5, 4, 3, 2, 1}                                   */
void reverse_array(int arr[], int len)
{
    int size = len - 1;

    for (int i = 0; i < len / 2; i++)
    {
        int temp = arr[i];
        arr[i] = arr[size];
        arr[size] = temp;
        size -= 1;
    }
}

/* 2.5  Sort ascending using bubble sort, in place.                          */
void bubble_sort(int arr[], int len)
{
    for (int j = 0; j < len; j++)
    {
        for (int i = 0; i < len - 1; i++)
        {
            if (arr[i + 1] < arr[i]) {
                int temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;
            }
        }
    }
}

/* 2.6  Return 1 if arr is sorted ascending (equal neighbours are fine),
 *      0 otherwise. Arrays of length 0 or 1 count as sorted.               */
int is_sorted(int arr[], int len)
{
    int sorted = 1;

    if (len <= 1)
        return sorted;

    for (int i = 0; i < len - 1; i++)
    {
        if (arr[i + 1] < arr[i])
            sorted = 0;
    }

    return sorted;
}

/* 2.7  Return the largest value that is strictly SMALLER than the maximum.
 *      There are always at least two different values.
 *      {5, 1, 5, 3} -> 3   (not 5!)                                         */
int second_largest(int arr[], int len)
{
    int secondLargest, high, low = 0;

    for (int i = 0; i < len; i++)
    {
        if (arr[i] < low)
            low = arr[i];
        if (arr[i] > high)
            high = arr[i];
        if (arr[i] > low && arr[i] < high)
            secondLargest = arr[i];
    }

    return secondLargest;
}

/* 2.8  Transpose the 3x3 matrix IN PLACE (rows become columns).
 *      1 2 3        1 4 7
 *      4 5 6   ->   2 5 8
 *      7 8 9        3 6 9                                                    */
void transpose3(int m[3][3])
{
    for (int row = 0; row < 2; row++)
    {
        for (int col = 1; col < 3; col++)
        {
            int temp = m[row][col];
            m[row][col] = m[col][row];
            m[col][row] = temp;
        }
    }
}

/* 2.9  Matrix multiplication: result = a x b (all 3x3).
 *      result[i][j] = sum over k of a[i][k] * b[k][j]                       */
void matmul3(int a[3][3], int b[3][3], int result[3][3])
{
    // TODO
    (void)a; (void)b; (void)result;
}

/* 2.10 Tic-tac-toe. Each cell is 'X', 'O' or '.' (empty).
 *      Return 'X' or 'O' if that player has 3 in a row (row, column or
 *      either diagonal), otherwise return '.'.
 *      There will never be two winners on the same board.                  */
char ttt_winner(char board[3][3])
{
    // TODO
    (void)board;
    return '?';
}

/* ===========================================================================
 *  PART 3 — STRINGS   (no <string.h>!)
 * ===========================================================================
 */

/* 3.1  Return the length of s (not counting the '\0').                      */
int my_strlen(char *s)
{
    int count = 0;
    
    while (s[count] != '\0')
        count++;

    return count;
}

/* 3.2  Copy src into dest, INCLUDING the '\0'. dest is big enough.          */
void my_strcpy(char *dest, char *src)
{
    int stringLength = my_strlen(src);
    
    for (int i = 0; i < stringLength; i++)
    {
        dest[i] = src[i];
    }

    dest[stringLength] = '\0';
}

/* 3.3  Compare two strings alphabetically (by char value):
 *      return a negative number if a < b, 0 if equal, positive if a > b.
 *      "apple" vs "banana" -> negative     "abc" vs "ab" -> positive        */
int my_strcmp(char *a, char *b)
{
    int aLength = my_strlen(a);
    int bLength = my_strlen(b);
    int length;

    if (a < b)
        length = bLength;
    else 
        length = aLength;

    for (int i = 0; i < length; i++)
    {
        if (a[i] < b[i])
            return -1;
        else if (b[i] < a[i])
            return 1;
    }
    return 0;
}

/* 3.4  Reverse s IN PLACE. "hello" -> "olleh"                                */
void reverse_string(char *s)
{
    int len = my_strlen(s);
    int j = len - 1;

    for (int i = 0; i < len / 2; i++)
    {
        char temp = s[j];
        s[j] = s[i];
        s[i] = temp; 
        j--;
    }

    s[len] = '\0';    
}

/* 3.5  Return 1 if s reads the same backwards (case-sensitive), else 0.
 *      "racecar" -> 1   "ab" -> 0   "" -> 1                                 */
int is_palindrome(char *s)
{
    int len = my_strlen(s);
    int j = len - 1;
    int result = 1;

    for (int i = 0; i < len / 2; i++)
    {
        if (s[i] != s[j])
            result = 0;

        j--;
    }

   return result;
}

/* 3.6  Return how many times c appears in s.                                */
int count_char(char *s, char c)
{
    int len = my_strlen(s);
    int result = 0;

    for (int i = 0; i < len; i++)
    {
        if (s[i] == c)
            result++;
    }

   return result;
}

/* 3.7  Convert lowercase letters a-z to uppercase IN PLACE. Leave
 *      everything else alone. "Hello, World 42!" -> "HELLO, WORLD 42!"
 *      Hint: 'a' - 'A' is the distance between the cases.                 */
void to_upper(char *s)
{
    // TODO
    (void)s;
    int len = my_strlen(s);

    for (int i = 0; i < len; i++)
    {
        
    }
}

/* 3.8  Count the words in s. Words are separated by one or more spaces,
 *      and there may be spaces at the start or end.
 *      "  hello   world  " -> 2     "" -> 0     "   " -> 0                  */
int count_words(char *s)
{
    // TODO

    // if this charcter is space and the next is a character 
    // word++;
    (void)s;
    return -999;
}

/* 3.9  Caesar cipher IN PLACE: shift every letter forward by shift
 *      (0..25), wrapping around z->a and Z->A. Keep the case. Leave
 *      non-letters alone.
 *      "Hello, World!" shift 3 -> "Khoor, Zruog!"    "xyz" shift 3 -> "abc" */
void caesar(char *s, int shift)
{
    // TODO
    (void)s; (void)shift;
}

/* 3.10 Convert a string of digits (optionally starting with '-') to an int.
 *      Like atoi(), but write it yourself.
 *      "123" -> 123    "-45" -> -45    "007" -> 7                           */
int string_to_int(char *s)
{
    // TODO
    (void)s;
    return -999;
}

/* 3.11 The reverse: write n as text into buf (buf is big enough).
 *      0 -> "0"    -120 -> "-120"
 *      Hint: digits come out backwards with % 10... you have reverse_string. */
void int_to_string(int n, char *buf)
{
    // TODO
    (void)n; (void)buf;
}

/* ===========================================================================
 *  PART 4 — TRACE THE CODE  (pen and paper: do NOT run these!)
 *  Read each snippet and replace -999 with the value you predict.
 * ===========================================================================
 */

/* Q1
 *   int x = 5;
 *   int *p = &x;
 *   *p = *p + 3;
 *   x = x * 2;
 *   What is *p ?                                                            */
int q1 = 16;

/* Q2
 *   void f(int *n) { *n = *n * 10; }
 *   ...
 *   int y = 4;
 *   f(&y);
 *   f(&y);
 *   What is y ?                                                             */
int q2 = 400;

/* Q3
 *   void g(int n) { n = 100; }
 *   ...
 *   int z = 7;
 *   g(z);
 *   What is z ?                                                             */
int q3 = 7;

/* Q4
 *   char s[] = "hello";
 *   What is sizeof s ?                                                      */
int q4 = 6;

/* Q5
 *   char s[10] = "hi";
 *   What is sizeof s ?                                                      */
int q5 = 10;

/* Q6
 *   int r = 7 / 2 * 2;
 *   What is r ?                                                             */
int q6 = 6;

/* Q7
 *   int m = -7 % 3;
 *   What is m ?                                                             */
int q7 = -1;

/* Q8
 *   int count = 0;
 *   for (int i = 0; i < 10; i += 3)
 *       count++;
 *   What is count ?                                                         */
int q8 = 4;

/* Q9
 *   int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
 *   What is m[1][0] + m[0][2] ?                                             */
int q9 = 7;

/* Q10
 *   int a = 1, b = 2;
 *   int *p = &a;
 *   int *q = &b;
 *   p = q;
 *   *p = 50;
 *   What is a ?                                                             */
int q10 = 1;


/* ###########################################################################
 * ###########################################################################
 *
 *                 TEST HARNESS — DO NOT EDIT BELOW THIS LINE
 *
 * ###########################################################################
 * ###########################################################################
 */

#include <stdlib.h>

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define BOLD  "\033[1m"
#define RESET "\033[0m"

static int part_pass, part_total;
static int all_pass, all_total;

static void begin_part(const char *title)
{
    part_pass = 0;
    part_total = 0;
    printf("\n" BOLD "=== %s ===" RESET "\n", title);
}

static void end_part(void)
{
    printf(BOLD "--> Part score: %d/%d" RESET "\n", part_pass, part_total);
    all_pass += part_pass;
    all_total += part_total;
}

static void report(const char *name, int ok)
{
    part_total++;
    if (ok) {
        part_pass++;
        printf("  " GREEN "[PASS]" RESET " %s\n", name);
    } else {
        printf("  " RED "[FAIL]" RESET " %s", name);
    }
}

static void check_int(const char *name, int got, int expected)
{
    report(name, got == expected);
    if (got != expected)
        printf("  ->  expected %d, got %d\n", expected, got);
}

static void check_char(const char *name, char got, char expected)
{
    report(name, got == expected);
    if (got != expected)
        printf("  ->  expected '%c', got '%c'\n", expected, got);
}

static void check_double(const char *name, double got, double expected)
{
    double diff = got - expected;
    if (diff < 0) diff = -diff;
    report(name, diff < 1e-9);
    if (diff >= 1e-9)
        printf("  ->  expected %g, got %g\n", expected, got);
}

static int str_equal(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i])
        i++;
    return a[i] == b[i];
}

static void check_str(const char *name, const char *got, const char *expected)
{
    int ok = str_equal(got, expected);
    report(name, ok);
    if (!ok)
        printf("  ->  expected \"%s\", got \"%s\"\n", expected, got);
}

static void print_arr(const int *arr, int len)
{
    printf("{");
    for (int i = 0; i < len; i++)
        printf("%s%d", i ? ", " : "", arr[i]);
    printf("}");
}

static void check_arr(const char *name, const int *got, const int *expected, int len)
{
    int ok = 1;
    for (int i = 0; i < len; i++)
        if (got[i] != expected[i])
            ok = 0;
    report(name, ok);
    if (!ok) {
        printf("  ->  expected ");
        print_arr(expected, len);
        printf(", got ");
        print_arr(got, len);
        printf("\n");
    }
}

static void check_matrix(const char *name, int got[3][3], int expected[3][3])
{
    int ok = 1;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (got[i][j] != expected[i][j])
                ok = 0;
    report(name, ok);
    if (!ok) {
        printf("\n      expected      got\n");
        for (int i = 0; i < 3; i++) {
            printf("      ");
            for (int j = 0; j < 3; j++) printf("%4d", expected[i][j]);
            printf("  ");
            for (int j = 0; j < 3; j++) printf("%4d", got[i][j]);
            printf("\n");
        }
    }
}

static void check_sign(const char *name, int got, int expected_sign)
{
    int sign = (got > 0) - (got < 0);
    const char *words[] = {"negative", "zero", "positive"};
    report(name, sign == expected_sign);
    if (sign != expected_sign)
        printf("  ->  expected %s, got %d\n", words[expected_sign + 1], got);
}

/* ------------------------------------------------------------------------- */

static void test_part1(void)
{
    begin_part("PART 1 - POINTERS");

    int x = 1, y = 2;
    swap(&x, &y);
    check_int("swap: x after swap(&x, &y)  (x was 1, y was 2)", x, 2);
    check_int("swap: y after swap(&x, &y)", y, 1);

    int q = -999, r = -999;
    divmod(17, 5, &q, &r);
    check_int("divmod(17, 5): quotient", q, 3);
    check_int("divmod(17, 5): remainder", r, 2);
    divmod(-17, 5, &q, &r);
    check_int("divmod(-17, 5): quotient  (C rounds toward zero)", q, -3);
    check_int("divmod(-17, 5): remainder (takes the sign of -17)", r, -2);

    int mm[] = {4, -2, 9, 0, 9, -2, 3};
    int mn = -999, mx = -999;
    min_max(mm, 7, &mn, &mx);
    check_int("min_max {4,-2,9,0,9,-2,3}: min", mn, -2);
    check_int("min_max {4,-2,9,0,9,-2,3}: max", mx, 9);
    int one[] = {42};
    mn = -999; mx = -999;
    min_max(one, 1, &mn, &mx);
    check_int("min_max {42}: min", mn, 42);
    check_int("min_max {42}: max", mx, 42);

    int v = 15;
    clamp(&v, 0, 10);
    check_int("clamp(15, 0, 10)", v, 10);
    v = -3;
    clamp(&v, 0, 10);
    check_int("clamp(-3, 0, 10)", v, 0);
    v = 5;
    clamp(&v, 0, 10);
    check_int("clamp(5, 0, 10)", v, 5);

    int ff[] = {3, 8, 5, 8, 1};
    report("find_first {3,8,5,8,1} target 8 -> &arr[1]", find_first(ff, 5, 8) == &ff[1]);
    if (find_first(ff, 5, 8) != &ff[1]) printf("  ->  wrong pointer\n");
    report("find_first {3,8,5,8,1} target 1 -> &arr[4]", find_first(ff, 5, 1) == &ff[4]);
    if (find_first(ff, 5, 1) != &ff[4]) printf("  ->  wrong pointer\n");
    report("find_first {3,8,5,8,1} target 7 -> NULL", find_first(ff, 5, 7) == NULL);
    if (find_first(ff, 5, 7) != NULL) printf("  ->  expected NULL\n");

    int a = 3, b = 1, c = 2;
    sort3(&a, &b, &c);
    int got1[] = {a, b, c}, exp1[] = {1, 2, 3};
    check_arr("sort3(3, 1, 2)", got1, exp1, 3);
    a = 9; b = 9; c = -4;
    sort3(&a, &b, &c);
    int got2[] = {a, b, c}, exp2[] = {-4, 9, 9};
    check_arr("sort3(9, 9, -4)", got2, exp2, 3);
    a = 1; b = 2; c = 3;
    sort3(&a, &b, &c);
    int got3[] = {a, b, c}, exp3[] = {1, 2, 3};
    check_arr("sort3(1, 2, 3)", got3, exp3, 3);

    end_part();
}

static void test_part2(void)
{
    begin_part("PART 2 - ARRAYS");

    int s1[] = {1, 2, 3, 4, 5};
    int s2[] = {-5, 10, -5};
    check_int("array_sum {1,2,3,4,5}", array_sum(s1, 5), 15);
    check_int("array_sum {-5,10,-5}", array_sum(s2, 3), 0);
    check_int("array_sum (len 0)", array_sum(s1, 0), 0);

    int av1[] = {1, 2, 3, 4};
    int av2[] = {7};
    int av3[] = {1, 2};
    check_double("array_average {1,2,3,4}", array_average(av1, 4), 2.5);
    check_double("array_average {7}", array_average(av2, 1), 7.0);
    check_double("array_average {1,2}", array_average(av3, 2), 1.5);

    int oc[] = {1, 3, 3, 7, 3, 1};
    check_int("count_occurrences of 3 in {1,3,3,7,3,1}", count_occurrences(oc, 6, 3), 3);
    check_int("count_occurrences of 1", count_occurrences(oc, 6, 1), 2);
    check_int("count_occurrences of 9", count_occurrences(oc, 6, 9), 0);

    int r1[] = {1, 2, 3, 4, 5}, r1e[] = {5, 4, 3, 2, 1};
    reverse_array(r1, 5);
    check_arr("reverse_array {1,2,3,4,5}", r1, r1e, 5);
    int r2[] = {1, 2, 3, 4}, r2e[] = {4, 3, 2, 1};
    reverse_array(r2, 4);
    check_arr("reverse_array {1,2,3,4} (even length)", r2, r2e, 4);
    int r3[] = {42}, r3e[] = {42};
    reverse_array(r3, 1);
    check_arr("reverse_array {42}", r3, r3e, 1);

    int b1[] = {5, -1, 3, 3, 0, 8, -7}, b1e[] = {-7, -1, 0, 3, 3, 5, 8};
    bubble_sort(b1, 7);
    check_arr("bubble_sort {5,-1,3,3,0,8,-7}", b1, b1e, 7);
    int b2[] = {1, 2, 3}, b2e[] = {1, 2, 3};
    bubble_sort(b2, 3);
    check_arr("bubble_sort {1,2,3} (already sorted)", b2, b2e, 3);
    int b3[] = {3, 2, 1}, b3e[] = {1, 2, 3};
    bubble_sort(b3, 3);
    check_arr("bubble_sort {3,2,1}", b3, b3e, 3);

    int is1[] = {1, 2, 2, 5}, is2[] = {1, 3, 2}, is3[] = {9};
    check_int("is_sorted {1,2,2,5}", is_sorted(is1, 4), 1);
    check_int("is_sorted {1,3,2}", is_sorted(is2, 3), 0);
    check_int("is_sorted {9}", is_sorted(is3, 1), 1);
    check_int("is_sorted (len 0)", is_sorted(is3, 0), 1);

    int sl1[] = {5, 1, 5, 3}, sl2[] = {2, 1}, sl3[] = {-1, -5, -3};
    check_int("second_largest {5,1,5,3}", second_largest(sl1, 4), 3);
    check_int("second_largest {2,1}", second_largest(sl2, 2), 1);
    check_int("second_largest {-1,-5,-3}", second_largest(sl3, 3), -3);

    int t[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int te[3][3] = {{1, 4, 7}, {2, 5, 8}, {3, 6, 9}};
    transpose3(t);
    check_matrix("transpose3", t, te);

    int ma[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int id[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    int mb[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    int res[3][3] = {{0}};
    matmul3(ma, id, res);
    check_matrix("matmul3 (A x identity = A)", res, ma);
    int mexp[3][3] = {{30, 24, 18}, {84, 69, 54}, {138, 114, 90}};
    int res2[3][3] = {{0}};
    matmul3(ma, mb, res2);
    check_matrix("matmul3 (A x B)", res2, mexp);

    char g1[3][3] = {{'X', 'X', 'X'}, {'O', 'O', '.'}, {'.', '.', '.'}};
    char g2[3][3] = {{'X', 'O', 'X'}, {'X', 'O', '.'}, {'.', 'O', '.'}};
    char g3[3][3] = {{'X', 'O', '.'}, {'O', 'X', '.'}, {'.', '.', 'X'}};
    char g4[3][3] = {{'X', 'X', 'O'}, {'X', 'O', '.'}, {'O', '.', '.'}};
    char g5[3][3] = {{'X', 'O', 'X'}, {'X', 'O', 'O'}, {'O', 'X', 'X'}};
    char g6[3][3] = {{'.', '.', '.'}, {'.', '.', '.'}, {'.', '.', '.'}};
    check_char("ttt_winner: X wins top row", ttt_winner(g1), 'X');
    check_char("ttt_winner: O wins middle column", ttt_winner(g2), 'O');
    check_char("ttt_winner: X wins diagonal", ttt_winner(g3), 'X');
    check_char("ttt_winner: O wins anti-diagonal", ttt_winner(g4), 'O');
    check_char("ttt_winner: full board, draw", ttt_winner(g5), '.');
    check_char("ttt_winner: empty board", ttt_winner(g6), '.');

    end_part();
}

static void test_part3(void)
{
    begin_part("PART 3 - STRINGS");

    check_int("my_strlen(\"hello\")", my_strlen("hello"), 5);
    check_int("my_strlen(\"\")", my_strlen(""), 0);
    check_int("my_strlen(\"a b c\")", my_strlen("a b c"), 5);

    char dest[32] = "";
    my_strcpy(dest, "copy me!");
    check_str("my_strcpy(\"copy me!\")", dest, "copy me!");
    char dest2[32] = "old content";
    my_strcpy(dest2, "");
    check_str("my_strcpy(\"\") over \"old content\"", dest2, "");

    check_sign("my_strcmp(\"apple\", \"banana\")", my_strcmp("apple", "banana"), -1);
    check_sign("my_strcmp(\"pear\", \"pear\")", my_strcmp("pear", "pear"), 0);
    check_sign("my_strcmp(\"abc\", \"ab\")", my_strcmp("abc", "ab"), 1);
    check_sign("my_strcmp(\"ab\", \"abc\")", my_strcmp("ab", "abc"), -1);
    check_sign("my_strcmp(\"\", \"\")", my_strcmp("", ""), 0);

    char rs1[] = "hello";
    reverse_string(rs1);
    check_str("reverse_string(\"hello\")", rs1, "olleh");
    char rs2[] = "abcd";
    reverse_string(rs2);
    check_str("reverse_string(\"abcd\")", rs2, "dcba");
    char rs3[] = "";
    reverse_string(rs3);
    check_str("reverse_string(\"\")", rs3, "");

    check_int("is_palindrome(\"racecar\")", is_palindrome("racecar"), 1);
    check_int("is_palindrome(\"abba\")", is_palindrome("abba"), 1);
    check_int("is_palindrome(\"a\")", is_palindrome("a"), 1);
    check_int("is_palindrome(\"\")", is_palindrome(""), 1);
    check_int("is_palindrome(\"ab\")", is_palindrome("ab"), 0);
    check_int("is_palindrome(\"Racecar\")  (case-sensitive)", is_palindrome("Racecar"), 0);

    check_int("count_char(\"mississippi\", 's')", count_char("mississippi", 's'), 4);
    check_int("count_char(\"mississippi\", 'z')", count_char("mississippi", 'z'), 0);
    check_int("count_char(\"\", 'a')", count_char("", 'a'), 0);

    char up[] = "Hello, World 42!";
    to_upper(up);
    check_str("to_upper(\"Hello, World 42!\")", up, "HELLO, WORLD 42!");
    char up2[] = "already UPPER";
    to_upper(up2);
    check_str("to_upper(\"already UPPER\")", up2, "ALREADY UPPER");

    check_int("count_words(\"hello world\")", count_words("hello world"), 2);
    check_int("count_words(\"  hello   world  \")", count_words("  hello   world  "), 2);
    check_int("count_words(\"one\")", count_words("one"), 1);
    check_int("count_words(\"a b c d\")", count_words("a b c d"), 4);
    check_int("count_words(\"\")", count_words(""), 0);
    check_int("count_words(\"   \")", count_words("   "), 0);

    char c1[] = "Hello, World!";
    caesar(c1, 3);
    check_str("caesar(\"Hello, World!\", 3)", c1, "Khoor, Zruog!");
    char c2[] = "xyz";
    caesar(c2, 3);
    check_str("caesar(\"xyz\", 3)", c2, "abc");
    char c3[] = "XYZ";
    caesar(c3, 1);
    check_str("caesar(\"XYZ\", 1)", c3, "YZA");
    char c4[] = "Zebra";
    caesar(c4, 25);
    check_str("caesar(\"Zebra\", 25)", c4, "Ydaqz");
    char c5[] = "no change";
    caesar(c5, 0);
    check_str("caesar(\"no change\", 0)", c5, "no change");

    check_int("string_to_int(\"123\")", string_to_int("123"), 123);
    check_int("string_to_int(\"-45\")", string_to_int("-45"), -45);
    check_int("string_to_int(\"0\")", string_to_int("0"), 0);
    check_int("string_to_int(\"007\")", string_to_int("007"), 7);
    check_int("string_to_int(\"2147483647\")", string_to_int("2147483647"), 2147483647);

    char buf[32] = "";
    int_to_string(0, buf);
    check_str("int_to_string(0)", buf, "0");
    int_to_string(7, buf);
    check_str("int_to_string(7)", buf, "7");
    int_to_string(12345, buf);
    check_str("int_to_string(12345)", buf, "12345");
    int_to_string(-120, buf);
    check_str("int_to_string(-120)", buf, "-120");
    int_to_string(-1, buf);
    check_str("int_to_string(-1)", buf, "-1");

    end_part();
}

/* Answers are scrambled so a quick glance doesn't spoil them. */
static int unscramble(int v) { return v ^ 0x5F3; }

static void check_trace(const char *name, int got, int scrambled)
{
    int expected = unscramble(scrambled);
    report(name, got == expected);
    if (got != expected)
        printf("  ->  your answer %d is wrong. Re-read the snippet, then run it to see why.\n", got);
}

static void test_part4(void)
{
    begin_part("PART 4 - TRACE THE CODE");

    check_trace("Q1  (*p after x = x * 2)", q1, 1507);
    check_trace("Q2  (f called twice)", q2, 1123);
    check_trace("Q3  (pass by value)", q3, 1524);
    check_trace("Q4  (sizeof \"hello\" array)", q4, 1525);
    check_trace("Q5  (sizeof char[10])", q5, 1529);
    check_trace("Q6  (7 / 2 * 2)", q6, 1525);
    check_trace("Q7  (-7 % 3)", q7, -1524);
    check_trace("Q8  (loop with i += 3)", q8, 1527);
    check_trace("Q9  (2D array indexing)", q9, 1524);
    check_trace("Q10 (reassigning a pointer)", q10, 1522);

    end_part();
}

int main(int argc, char *argv[])
{
    int only = 0;
    if (argc > 1)
        only = atoi(argv[1]);

    printf(BOLD "Beej's Guide to C - Checkpoint exam (chapters 2-7)" RESET "\n");

    if (only == 0 || only == 1) test_part1();
    if (only == 0 || only == 2) test_part2();
    if (only == 0 || only == 3) test_part3();
    if (only == 0 || only == 4) test_part4();

    printf("\n" BOLD "TOTAL: %d/%d" RESET "\n", all_pass, all_total);
    if (all_total > 0 && all_pass == all_total)
        printf(GREEN BOLD "All tests passed - on to chapter 8 (structs)!" RESET "\n");
    else
        printf("Keep going! Fix the FAILs above and re-run.\n");

    return all_pass == all_total ? 0 : 1;
}