/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/03 18:34:20 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"


char	*cut(char *next, char *str, int *i)
{
	int	j;
	
	j = 0;
	next = malloc(BUFFER_SIZE);
	while (j < BUFFER_SIZE - *i)
	{
		next = str;
		str++;
		next++;
		j++;
	}
	*next = 0;
	return (next - (j - 1));
}

char	*cpy(char *str)
{
	char	*str2;
	int		i;
	if (!str)
		return (NULL);
	i = 0;
	while (*str != '\n' && *str)
	{
		str2  = str;
		str++;
		str2++;
		i++;
		if (*str == '\n')
		{
			str2  = str;
			i++;
		}
	}
	*str = 0;
	return(str2 - i);
}
int	j;

char	*next_l(char *str, char *next, int *i, char nl)
{
	*i = 0;
	j = 0;
	
	while (*str != '\n' && *str)
	{
		str++;
		nl = *str;
		*i += 1;	
	}
	if (*str == '\n')
	{
		nl = *str;
		next = cut(next, str, i);
		j++;
	}
	return(next);
}

static	int		i;

char	*get_next_line(int fd)
{
	char	*str;
	static	char	*next;
	char	c;
	
	str = malloc(BUFFER_SIZE);
	if (!str)
	return (NULL);
	if (j)
	{
		// printf("> %d <", 5 );
		str = next;
		read(fd, str + (BUFFER_SIZE - i - 1), i + 1);
		next = next_l(str, next, &i, c);
		return(cpy(str));
	}
	while (c == '\n')
	{
		read(fd, str, BUFFER_SIZE);
		printf("%s", str);
		next = next_l(str, next, &i, c);
	}
	
	if (i < BUFFER_SIZE)
	{
		return(cpy(str));
	}
	str[i] = 0;
	return (str);
}
