/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/02 19:24:41 by bbaha            ###   ########.fr       */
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
		str++;
		next++;
		next = str;
		j++;
	}
	*next = 0;
	// printf("%s\n", next - j - 1);
	return (next - (j - 1));
}

char	*cpy(char *str)
{
	char	*str2;
	int		i;
	
	while (*str != '\n' && *str)
	
	i = 0;
	while (*str != '\n')
	{
		str2  = str;
		str++;
		str2++;
		i++;
	}
	*str = 0;
	return(str2 - i);
}
int	j = 0;

char	*next_l(char *str, char *next, int *i)
{
	while (*str != '\n' && *str)
	{
		str++;
		i++;	
	}
	if (*str == '\n')
	{
		next = cut(next, str, i);
		printf("> %p <\n", next);
		j++;
	}
	return(next);
}

char	*get_next_line(int fd)
{
	char	*str;
	static	char	*next;
	int	i;
	
	i = 0;
	str = malloc(BUFFER_SIZE);
	if (!str)
	return (NULL);
	read(fd, str, BUFFER_SIZE);
	next = next_l(str, next, &i);
	printf("> %s <\n", next);
	if (i < BUFFER_SIZE)
	{
		return(cpy(str));
	}
	// if (j > 1)
	// {
	// 	return(cpy(next));
	// }
	// printf("next is %s\n", next);
	str[i] = 0;
	return (str);
}
