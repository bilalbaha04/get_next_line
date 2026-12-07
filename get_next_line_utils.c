/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:07:58 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/05 22:06:53 by bbaha            ###   ########.fr       */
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
