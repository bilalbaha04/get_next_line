/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/07 00:17:18 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	check_nl(char *save, int *i)
{
	while (save[*i] && *i < ft_len(save))
	{
		if (save[*i] == '\n')
			return (*i + 1);
		*i += 1;
	}
	return (*i);
}

char	*cpy(char *save, char *str, int a)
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

char	*next_l(char *str, char *next, char **save, int size)
{
	int		i;
	char	*save2;
	
	i = 0;
	if (ft_len(*save) != 0)
	{
		str = ft_strjoin(str, *save, check_nl(*save, &i));
		if (i + 1 < ft_len(*save))
		{
			save2 = *save;
			*save = cpy( *save, save2 + i + 1, ft_len(save2) - (i + 1));
			free(save2);
		}
		else
		{
			free(*save);
			*save = 0;
		}
		return (str);
	}
	i = 0;
	while (i < size)
	{
		if (*next == '\n')
		{
			*save = cpy(*save, ++next, size - i - 1);
			i++;
			break;
		}
		next++;
		i += 1;
	}
	if (*(next - 1) == '\n')
	{
		str = ft_strjoin(str, next - i, i);
	}
	else
	{
		str = ft_strjoin(str, next - size, size);
	}
	return(str);
}


char	*get_next_line(int fd)
{
	static	char *save;
	char		*next;
	char		*str;
	int			k = 1;

	next = malloc((size_t)BUFFER_SIZE);
	str = malloc((size_t)BUFFER_SIZE + 1);
	*str = 0;
	if (!next || !str)
	return (NULL);
	if (ft_len(save) != 0)
		str = next_l(str, save, &save, BUFFER_SIZE - ft_len(save));
	while (k > 0)
	{
		if (ft_len(save) != 0)
			break;
		k = read(fd, next, BUFFER_SIZE);
		str = next_l(str, next, &save, k);
		if (*next == '\n')
			break;
	}
	if (k == 0 && ft_len(str) == 0)
	{
		free(str);
		str = 0;
	}
	return (str);
}
