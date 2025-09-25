/****************************************************************************************************
 * Name: coordinate_conversion.c                                                                    *
 * File creation date: 2024-02-21                                                                   *
 * 1.0 date: 2024-02-21                                                                             *
 * Last modification date: 2024-02-23                                                               *
 * Author: Ryan Wells                                                                               *
 * Additional credit: Thanks to Josh Taylor (joshtaylor314.dev | github.com/babybluesedans)         *
 *                      for the initial drafts of calculate_letter_digits() and lower_boundary()    *
 * Purpose: Toy program that converts a coordinate from a number to a letter (like in Battleship)   *
 *            and vice-versa. Created in service of a different project.                            *
 ****************************************************************************************************/

#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NUMBER 321272405 // Because of the use of the pow() function, combined with the int32_t limit.
#define MAX_LETTER "ZZZZZZ"
#define NUM_LETTERS 26
#define ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define MAX_INPUT 4000
#define INT32_MAXIMUM_STRING STRINGIZE2(INT32_MAX)
#define STRINGIZE2(x) STRINGIZE(x)
#define STRINGIZE(x) #x

int error_code = 0;

int32_t convert_letters_to_numbers(char *letter_coordinate);
int letter_position_in_alphabet(char letter);
char *ystr(int32_t y_coordinate);
int calculate_letter_digits(int32_t number_to_convert);
int32_t lower_boundary(int base, int power);
int calculate_letter_index(int32_t current_number, int current_digit, int32_t lower_boundary);

int main(void)
{
    for (;;)
    {
        (void) printf("Input letter or number to convert.\nNumber must be from 0 to %d, letter must be from A to %s.\nZero must be written as a single digit; nonzero numbers must not contain leading zeroes.\n-1 to quit\n> ", MAX_NUMBER, MAX_LETTER);

        char input[MAX_INPUT + 1] = {0};

        int c = 0, i = 0;
        while ((c = getchar()) != '\n' && c != EOF)
        {
            if (i < MAX_INPUT)
                input[i++] = toupper(c);
        }
        input[i] = '\0';

        //Quit?:
        if (strcmp(input, "-1") == 0)
            break;

        bool letter = 0, number = 0, other = 0;
        int n = strlen(input);
        for (i = 0; i < n; i++)
        {
            if (isalpha(input[i]))
                letter = true;
            else if (isdigit(input[i]))
                number = true;
            else
                other = true;
        }

        // Validate:
        if (n == 0)
        {
            (void) printf("Invalid input.\n\n");
            while (getchar() != '\n');
        }
        else if ((letter && number) || other)
        {
            (void) printf("Invalid input.\n\n");
            while (getchar() != '\n');
        }
        else if (n > 1 && input[0] == '0')
        {
            (void) printf("Invalid input.\n\n");
            while (getchar() != '\n');
        }
        else if (letter)
        {
            if (n > 6)
            {
                (void) printf("Invalid input.\n\n");
                while (getchar() != '\n');
            }
            else
            {
                int32_t number_conversion = convert_letters_to_numbers(input);
                if (number_conversion != -1)
                {
                    (void) printf("%s = %d\n", input, number_conversion);
                    while (getchar() != '\n');
                }
            }
        }
        else
        {
            // First, ensure that user input will not exceed storage space of int32:
            bool too_big = false;
            int max_len = strlen(INT32_MAXIMUM_STRING);
            if (n > max_len)
            {
                (void) printf("Invalid input.\n\n");
                while (getchar() != '\n');
                too_big = true;
            }
            else if (n == max_len) // same length
            {
                for (i = 0; i < max_len; i++)
                    if (input[i] - '0' > INT32_MAXIMUM_STRING[i] - '0')
                    {
                        (void) printf("Invalid input.\n\n");
                        while (getchar() != '\n');
                        too_big = true;
                        break;
                    }
            }

            // Second, convert text to number, validate, and convert validated coordinate:
            if (!too_big)
            {
                // Convert input:
                int32_t typecast = 0;
                for (i = 0; i < n; i++)
                    typecast += (input[(n - 1) - i] - '0') * (pow(10, i));

                if (typecast > MAX_NUMBER)
                {
                    (void) printf("Invalid input.\n\n");
                    while (getchar() != '\n');
                }
                else
                {
                    char *letter_conversion = ystr(typecast);
                    if (letter_conversion != NULL)
                    {
                        (void) printf("%s = %s\n", input, letter_conversion);
                        free(letter_conversion);
                        while (getchar() != '\n');
                    }
                }
            }
        }

        if (error_code)
            break;
    }

    switch (error_code)
    {
        default: break;
        case 1: (void) printf("Encountered error. Error code 1: Unable to allocate memory for ystr.\n"); break;
        case 2: (void) printf("Encountered unexpected error. Error code 2: Passed character not in alphabet.\n"); break;
    }

    return 0;
}

int32_t convert_letters_to_numbers(char *letter_coordinate)
{
    int n = strlen(letter_coordinate);
    int32_t sum = 0;
    for (int i = 0, digit = n; i < n; i++, digit--)
    {
        int letter_position = letter_position_in_alphabet(letter_coordinate[i]);
        if (letter_position == -1)
        {
            error_code = 2;
            return -1;
        }
        sum += letter_position * pow(NUM_LETTERS, digit - 1);
    }

    return --sum; // Decrement to start from zero.
}

int letter_position_in_alphabet(char letter) // Positions start at 1
{
    for (int i = 0; i < NUM_LETTERS; i++)
    {
        if (ALPHABET[i] == letter)
            return ++i;
    }

    return -1; // Not in alphabet.
}

char *ystr(int32_t y_coordinate)
{
    int letters_wide = calculate_letter_digits(y_coordinate);
    char *str = malloc(sizeof(char) * (letters_wide + 1));
    if (str == NULL)
    {
        error_code = 1;
        return NULL;
    }
    for (int index = 0; index < letters_wide + 1; index++)
        str[index] = '\0';
    int digit = letters_wide;
    int str_index = 0;
    while (digit > 0)
    {
        int letter_index = calculate_letter_index(y_coordinate, digit, lower_boundary(NUM_LETTERS, digit - 1));
        str[str_index++] = ALPHABET[letter_index];
        y_coordinate -= (letter_index + 1) * pow(NUM_LETTERS, --digit);
    }

    return str;
}

int calculate_letter_digits(int32_t number_to_convert)
{
    int digits = 1;
    while (number_to_convert >= lower_boundary(NUM_LETTERS, digits))
        digits++;
    return digits;
}

int32_t lower_boundary(int base, int power)
{
    int32_t sum = 0;
    while (power > 0)
        sum += pow(base, power--);
    return sum;
}

int calculate_letter_index(int32_t current_number, int current_digit, int32_t lower_boundary)
{
    int counter = 0;
    while (current_number >= lower_boundary)
    {
        current_number -= pow(NUM_LETTERS, current_digit - 1);
        counter++;
    }
    return counter - 1;
}