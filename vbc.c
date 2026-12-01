#include <stdio.h>
#include <stdlib.h>
#include "vbc.h"

int		expr(void);	// protótipo: term() usa expr() antes da definição

char	*s;

void	unexpected(char c)
{
	if (c == '\0')
		printf("Unexpected end of input\n");
	else
		printf("Unexpected token '%c'\n", c);
}

int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

int	term(void)
{
	int	n;

	if (is_digit(*s))
		return (*s++ - '0');
	s++;		// pula '(' (já validado)
	n = expr();
	s++;		// pula ')'
	return (n);
}

int	factor(void)
{
	int	n;

	n = term();
	while (*s == '*')
	{
		s++;
		n *= term();
	}
	return (n);
}

int	expr(void)
{
	int	n;

	n = factor();
	while (*s == '+')
	{
		s++;
		n += factor();
	}
	return (n);
}

int	check_input(char *str)
{
	int		depth;
	int		i;
	char	prev;
	char	c;

	depth = 0;
	i = 0;
	prev = '\0';	// '\0' = "estou no início"
	while (str[i])
	{
		c = str[i];
		if (is_digit(c) || c == '(')
		{
			if (is_digit(prev) || prev == ')')
			{
				unexpected(c);
				return (1);
			}
			if (c == '(')
				depth++;
		}
		else if (c == ')' || c == '+' || c == '*')
		{
			if (!is_digit(prev) && prev != ')')
			{
				unexpected(c);
				return (1);
			}
			if (c == ')')
			{
				if (depth == 0)
				{
					unexpected(c);
					return (1);
				}
				depth--;
			}
		}
		else
		{
			unexpected(c);
			return (1);
		}
		prev = c;
		i++;
	}
	if ((!is_digit(prev) && prev != ')') || depth != 0)
	{
		unexpected('\0');
		return (1);
	}
	return (0);
}

int	main(int argc, char *argv[])
{
	if (argc != 2)
		return (1);
	if (check_input(argv[1]))
		return (1);
	s = argv[1];
	printf("%d\n", expr());
	return (0);
}
