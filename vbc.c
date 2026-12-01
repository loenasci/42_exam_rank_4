#include <stdio.h>
#include <stdlib.h>
int expr(void);

char *s;

void unexpected(char c)
{
    if (c == '\0')
        printf("Unexpected end of input\n");
    else
        printf("Unexpected token '%c'\n", c);
}

int term(void)
{
    int n = 0;
    if (*s >= '0' && *s <= '9')
        return (*s++ - '0');
    while (*s == '(')
    {
        s++;
        n = expr();
        s++;
    }
    return n;
}

int factor(void)
{
    int n = term();
    while (*s == '*')
    {
        s++;
        n *= term();
    }
    return n;
}

int expr(void)
{
    int n = factor();
    while (*s == '+')
    {
        s++;
        n += factor();
    }
    return n;
}

int check_input(char *str)
{
    int     p = 0;
    int     i = 0;
    char    last = '\0';

    while (str[i])
    {
        if (str[i] == '(')
            p++;
        else if (str[i] == ')')
            p--;
        if (p < 0) // ')' sem '(' aberto -> erro na hora
        {
            unexpected(')');
            return 1;
        }
        if (((str[i] < '0' || str[i] > '9') &&
             (str[i] != '(' && str[i] != ')') &&
             (str[i] != '+' && str[i] != '*')))
        {
            unexpected(str[i]);
            return 1;
        }
        // digito ou '(' nao podem vir depois de digito ou ')'
        if (((str[i] >= '0' && str[i] <= '9') || str[i] == '(') &&
            ((last >= '0' && last <= '9') || last == ')'))
        {
            unexpected(str[i]);
            return 1;
        }
        // ')', '+' e '*' so podem vir depois de digito ou ')'
        if ((str[i] == ')' || str[i] == '+' || str[i] == '*') &&
            !((last >= '0' && last <= '9') || last == ')'))
        {
            unexpected(str[i]);
            return 1;
        }
        last = str[i];
        i++;
    }
    // no fim: tem que terminar em digito ou ')' e sem '(' aberto
    if (p > 0 || !((last >= '0' && last <= '9') || last == ')'))
    {
        unexpected('\0');
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    int result;

    if (argc != 2)
        return 1;
    if (check_input(argv[1]))
        return 1;
    s = argv[1];
    result = expr();
    printf("%d\n", result);
    return 0;
}
