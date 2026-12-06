/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/06 16:12:28 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"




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

char	*next_l(char *str, char *next, char **save, int size)
{
	int	i;
	
	i = 0;
	if (ft_len(*save) != 0)
	{
		str = ft_strjoin(str, *save, ft_len(*save));
		free(*save);
		*save = 0;
		return (str);
	}
	while (i < size)
	{
		if (*next == '\n')
		{
			*save = cpy(++next, *save, size - i - 1);
			i++;
			break;
		}
		next++;
		i += 1;
	}
	if (*(next - 1) == '\n')
	{
		// printf(">>%s<<\n", *save);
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
	static	char *save;
	char		*next;
	char		*str;
	int			k = 1;

	next = malloc(BUFFER_SIZE);
	str = malloc(BUFFER_SIZE);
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
	if (k == 0)
	{
		free(str);
		str = 0;
	}
	// str[ft_len(str)] = 0;
	return (str);
}
