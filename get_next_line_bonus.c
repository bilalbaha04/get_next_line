/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:22:03 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/12 19:04:09 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	check_newl(char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (0);
		i++;
	}
	return (1);
}

static	char	*check_save(char *str, char **save)
{
	size_t	i;
	char	*f_save;

	i = 0;
	f_save = *save;
	str = ft_strjoin(str, *save, check_nl(*save, &i));
	if (i + 1 < ft_len(f_save))
	{
		*save = cpy(f_save + i + 1, ft_len(f_save) - (i + 1));
		free(f_save);
	}
	else
	{
		free(*save);
		*save = 0;
	}
	return (str);
}

static	char	*next_l(char *str, char *next, char **save, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		if (*next == '\n')
		{
			*save = cpy(++next, size - i - 1);
			i++;
			break ;
		}
		next++;
		i += 1;
	}
	if (*(next - 1) == '\n')
		str = ft_strjoin(str, next - i, i);
	else
		str = ft_strjoin(str, next - size, size);
	return (str);
}

static	ssize_t	reader(char **str, char **save, int fd)
{
	char	*next;
	ssize_t	ror;

	if (ft_len(*save) != 0)
		return (0);
	next = malloc((size_t)BUFFER_SIZE);
	if (!next)
		return (0);
	ror = read(fd, next, BUFFER_SIZE);
	if (ror <= 0)
	{
		free(next);
		return (ror);
	}
	*str = next_l(*str, next, save, ror);
	free(next);
	if (!*str)
		return (0);
	return (ror);
}

char	*get_next_line(int fd)
{
	static char	*save[MAX_FD];
	char		*str;
	ssize_t		ror;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= MAX_FD)
		return (0);
	str = malloc((size_t)BUFFER_SIZE + 1);
	if (!str)
		return (0);
	*str = 0;
	if (ft_len(save[fd]) != 0)
		str = check_save(str, &save[fd]);
	ror = 1;
	while (ror > 0 && check_newl(str) != 0)
		ror = reader(&str, &save[fd], fd);
	if (ror < 0 || ft_len(str) == 0)
	{
		free(str);
		str = 0;
	}
	return (str);
}
