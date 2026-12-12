/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:07:58 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/12 18:50:20 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_len(char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

size_t	check_nl(char *save, size_t *i)
{
	while (save[*i])
	{
		if (save[*i] == '\n')
			return (*i + 1);
		*i += 1;
	}
	return (*i);
}

char	*cpy(char *str, size_t a)
{
	char	*save;
	size_t	i;

	if (a == 0)
		return (0);
	save = malloc(a + 1);
	if (!save)
		return (0);
	i = 0;
	while (i < a)
	{
		save[i] = str[i];
		i++;
	}
	save[i] = 0;
	return (save);
}

char	*ft_strjoin(char *s1, char *s2, size_t lenn)
{
	char	*str;
	size_t	i;
	size_t	j;

	j = 0;
	i = 0;
	str = malloc(ft_len(s1) + lenn + 1);
	if (!str)
	{
		free(s1);
		return (0);
	}
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	while (j < lenn)
		str[i++] = s2[j++];
	str[i] = 0;
	free(s1);
	return (str);
}
