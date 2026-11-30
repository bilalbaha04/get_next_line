/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/11/30 15:08:50 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	cut(char *next, char *str, int i)
{
	int	j;
	
	j = 0;
	next = malloc(BUFFER_SIZE);
	while (j < BUFFER_SIZE - i)
	{
		*next = *str;
		str++;
		next++;
		j++;
	}
}

char	*cpy(char *str)
{
	char	*str2;

	str2 = malloc(BUFFER_SIZE);
	while (*str != '\n')
	{
		*str2  = *str;
		str++;
		str2++;
	}
	*str = 0;
	return(str2);
}

int	next_l(char *str, char *next)
{
	int		i;

	while (*str != '\n' || *str)
	{
		str++;
		i++;	
	}
	if (*str == '\n')
		cut(next, str, i);
	return(i);
}

static	char	*next;

char	*get_next_line(int fd)
{
	char	*str;
	int	i;
	
	str = malloc(BUFFER_SIZE);
	read(fd, str, BUFFER_SIZE);
	i = next_l(str, next);
	printf("%d", i);
	if (i < BUFFER_SIZE)
	{
		return(cpy(str - i));
	}
	str[i] = 0;
	return (str - i);
}
