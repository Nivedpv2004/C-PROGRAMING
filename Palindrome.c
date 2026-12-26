#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

int palindrome(int number)
{
    long long reverse = 0;
    int original= number;
    while( number !=0){
        reverse=reverse*10 + number%10;
        number=number/10;
    }
    printf("The reversed number of the original number is %lld\n",reverse);
    if(original == reverse)
    {
        return 1;
    }
    else{
        return 0;
    }
}

int is_word_palindrome(const char *word)
{
    size_t length = strlen(word);
    for (size_t i = 0; i < length / 2; ++i)
    {
        unsigned char left = word[i];
        unsigned char right = word[length - 1 - i];
        if (tolower(left) != tolower(right))
        {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    char input[101];
    printf("Enter a number or a word (up to 100 characters)\n");
    if (scanf("%100s", input) != 1)
    {
        return 1;
    }

    int next = getchar();
    if (next != EOF && !isspace(next))
    {
        printf("Input is too long\n");
        return 1;
    }

    char *end;
    errno = 0;
    long number = strtol(input, &end, 10);
    if (*end != '\0')
    {
        printf("The entered word is %sa palindrome word\n",
               is_word_palindrome(input) ? "" : "not ");
    }
    else if (errno == ERANGE || number < INT_MIN || number > INT_MAX)
    {
        printf("Number is out of range\n");
        return 1;
    }
    else
    {
        printf("The entered number is %sa palindrome number\n",
               palindrome((int)number) ? "" : "not ");
    }

    return 0;
}
