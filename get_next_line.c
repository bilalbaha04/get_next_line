/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/04 20:03:11 by bbaha            ###   ########.fr       */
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
	char	*rstr;
	static	char	*next;
	char	c;

	
	str = malloc(BUFFER_SIZE);
	rstr = str;
	if (!str)
	return (NULL);
	i = 0;
	while (i < 300)
	{
		read(fd, str, BUFFER_SIZE);
		// next = next_l(str, next, &i, c);
		rstr = ft_strjoin(rstr, str, BUFFER_SIZE);
		// printf("%s", rstr);
		i += BUFFER_SIZE;
	}
	rstr[i] = 0;
	return (rstr);
}
