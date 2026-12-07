/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:07:58 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/07 17:31:11 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t  ft_len(char *str)
{
	if (!str)
		return (0);
	if (*str)
		return (ft_len(++str) + 1);
	return (0);
}

size_t	check_nl(char *save, size_t *i)
{
	while (save[*i] && *i < ft_len(save))
	{
		if (save[*i] == '\n')
			return (*i + 1);
		*i += 1;
	}
	return (*i);
}

char	*cpy(char *save, char *str, size_t a)
{
	size_t		i;
	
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
	return(save);
}

char    *ft_strjoin(char *s1, char *s2, int lenn)
{
	int		i;
	int		j;
	char	*str;
	
	j = 0;
	i = 0;
	str = malloc(ft_len(s1) + lenn + 1);
	if (!str)
		return (0);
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
