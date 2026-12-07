/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/07 20:18:43 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*check_save(char *str, char **save)
{
	size_t	i;
	char	*f_save;
	
	str = ft_strjoin(str, *save, check_nl(*save, &i));
	if (i + 1 < ft_len(*save))
	{
		f_save = *save;
		*save = cpy( *save, f_save + i + 1, ft_len(f_save) - (i + 1));
		free(f_save);
	}
	else
	{
		free(*save);
		*save = 0;
	}
	return (str);
}

char	*next_l(char *str, char *next, char **save, size_t size)
{
	size_t	i;
	char	*save2;
	
	// i = 0;
	// if (ft_len(*save) != 0)
	// {
	// 	str = ft_strjoin(str, *save, check_nl(*save, &i));
	// 	if (i + 1 < ft_len(*save))
	// 	{
	// 		save2 = *save;
	// 		*save = cpy( *save, save2 + i + 1, ft_len(save2) - (i + 1));
	// 		free(save2);
	// 	}
	// 	else
	// 	{
	// 		free(*save);
	// 		*save = 0;
	// 	}
	// 	return (str);
	// }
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
		str = ft_strjoin(str, next - i, i);
	else
		str = ft_strjoin(str, next - size, size);
	return(str);
}


char	*get_next_line(int fd)
{
	static	char	*save;
	char			*next;
	char			*str;
	ssize_t			k;

	next = malloc((size_t)BUFFER_SIZE);
	str = malloc((size_t)BUFFER_SIZE + 1);
	if (!next || !str)
	return (NULL);
	*str = 0;
	if (ft_len(save) != 0)
		str = next_l(str, save, &save, BUFFER_SIZE - ft_len(save));
	k = 1;
	while (k > 0)
	{
		if (ft_len(save) != 0)
			break;
		k = read(fd, next, BUFFER_SIZE);
		if (k == 0)
			break;
		str = next_l(str, next, &save, k);
		if (*next == '\n')
		{
			break;
		}
	}
	if (k == 0 && ft_len(str) == 0)
	{
		free(str);
		str = 0;
	}
	free(next);
	return (str);
}
