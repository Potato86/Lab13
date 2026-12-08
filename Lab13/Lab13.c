#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define NAME_SIZE 50
#define BUF_SIZE 100
#define TEXT_SIZE 256

void toUpperStr(char* s);
void padTo40(char* s, int maxSize);
void doubleLast(char* s, int maxSize);
void findCapPairs(const char* s);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    char name[NAME_SIZE];
    char nameCopy[NAME_SIZE];
    char greeting[BUF_SIZE];

    printf("ЗАДАНИЕ 1\n");
    puts("Пожалуйста, введите ваше имя (латиницей): ");
    scanf("%49s", name);

    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    puts(greeting);

    strcpy(nameCopy, name);
    toUpperStr(nameCopy);
    strcpy(greeting, "Привет, ");
    strcat(greeting, nameCopy);
    puts(greeting);

    padTo40(greeting, BUF_SIZE);
    puts(greeting);

    printf("\nЗАДАНИЕ 2\n");
    strcpy(nameCopy, name);
    doubleLast(nameCopy, NAME_SIZE);
    strcpy(greeting, "Привет, ");
    strcat(greeting, nameCopy);
    strcat(greeting, "!");
    puts(greeting);

    printf("\nЗАДАНИЕ 3 (Вариант 21)\n");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    char text[TEXT_SIZE];
    puts("Введите строку из нескольких слов (латиницей):");
    if (fgets(text, TEXT_SIZE, stdin) != NULL)
    {
        size_t len = strlen(text);
        if (len > 0 && text[len - 1] == '\n')
        {
            text[len - 1] = '\0';
        }
        findCapPairs(text);
    }

    return 0;
}

void toUpperStr(char* s)
{
    while (*s != '\0')
    {
        *s = (char)toupper((unsigned char)*s);
        s++;
    }
}

void padTo40(char* s, int maxSize)
{
    int len = (int)strlen(s);
    while (len < 40 && len < maxSize - 1)
    {
        *(s + len) = '!';
        len++;
    }
    *(s + len) = '\0';
}

void doubleLast(char* s, int maxSize)
{
    int len = (int)strlen(s);
    if (len > 0 && len < maxSize - 1)
    {
        *(s + len) = *(s + len - 1);
        *(s + len + 1) = '\0';
    }
}

void findCapPairs(const char* s)
{
    char prevWord[NAME_SIZE] = "";
    char currWord[NAME_SIZE] = "";
    int hasPrev = 0;
    int found = 0;
    const char* p = s;

    while (*p != '\0')
    {
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }
        if (*p == '\0')
        {
            break;
        }

        int i = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t')
        {
            if (i < NAME_SIZE - 1)
            {
                currWord[i] = *p;
                i++;
            }
            p++;
        }
        currWord[i] = '\0';

        if (hasPrev && isupper((unsigned char)prevWord[0]) && isupper((unsigned char)currWord[0]))
        {
            printf("Найдена пара: %s %s\n", prevWord, currWord);
            found = 1;
        }

        strcpy(prevWord, currWord);
        hasPrev = 1;
    }

    if (!found)
    {
        printf("Двух соседних слов с заглавной буквы не найдено.\n");
    }
}