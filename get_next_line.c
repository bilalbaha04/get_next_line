/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/03 16:44:00 by bbaha            ###   ########.fr       */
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
	return (next - (j - 1));
}

char	*cpy(char *str)
{
	char	*str2;
	int		i;
	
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
int	j;

char	*next_l(char *str, char *next, int *i)
{
	*i = 0;
	j = 0;
	while (*str != '\n' && *str)
	{
		str++;
		*i += 1;	
	}
	if (*str == '\n')
	{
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
	
	str = malloc(BUFFER_SIZE);
	if (!str)
	return (NULL);
	if (j)
	{
		str = next;
		read(fd, str + (BUFFER_SIZE - i - 1), i + 1);
		next = next_l(str, next, &i);
		return(cpy(str));
	}
	read(fd, str, BUFFER_SIZE);
	next = next_l(str, next, &i);
	if (i < BUFFER_SIZE)
	{
		return(cpy(str));
	}
	str[i] = 0;
	return (str);
}
