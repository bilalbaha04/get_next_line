/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/05 22:12:10 by bbaha            ###   ########.fr       */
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

char	*cpy(char *str, char *save, int a)
{
	int		i;
	
	save = malloc(a + 1);
	if (!save)
		return (NULL);
	i = 0;
	while (i < a)
	{
		save[i] = str[i];
		i++;
	}
	save[i] = 0;
	return(save);
}
static	char *save;

char	*next_l(char *str, char *next, int size)
{
	int	i;
	
	i = 0;
	if (ft_len(save) != 0)
	{
		str = ft_strjoin(str, save, ft_len(save));
		free(save);
		save = 0;
		return (str);
	}
	while (i < size)
	{
		if (*next == '\n')
		{
			save = cpy(++next, save, size - i - 1);
			i++;
			break;
		}
			next++;
			i += 1;
	}
	if (*(next - 1) == '\n')
	{
		// printf(">>%s<<\n", save);
		str = ft_strjoin(str, next - i, i);
	}
	else
	{
		// printf("> %s <", next - size);
		str = ft_strjoin(str, next - size, size);
	}
	return(str);
}


char	*get_next_line(int fd)
{
	char		*next;
	char		*str;
	int			k = 1;

	next = malloc(BUFFER_SIZE);
	str = malloc(BUFFER_SIZE);
	if (!next || !str)
	return (NULL);
	while (k > 0)
	{
		k = read(fd, next, BUFFER_SIZE);
		str = next_l(str, next, k);
		if (ft_len(save) != 0)
			break;
	}
	str[ft_len(str)] = 0;
	return (str);
}
