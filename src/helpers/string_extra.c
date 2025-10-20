/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_extra.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 12:00:42 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 13:48:20 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "helpers.h"
#include "constants.h"

/*
 * Cuts the first word from the string.
 */
void	str_cut_first_word(char	*s)
{
	size_t	i;

	i = 0;
	while (s[i] && !is_space(s[i]))
		i++;
	s[i] = '\0';
}

/*
 * Copies src to dest and returns dest.
 */
char	*str_cpy(char *dest, const char *src)
{
	char	*start;

	start = dest;
	while (*src)
	{
		*dest = *src;
		dest++;
		src++;
	}
	*dest = '\0';
	return (start);
}

/*
 * Concatenates two strings.
 */
char	*str_cat(char *s1, char *s2)
{
	char	*dest;
	size_t	len;
	size_t	i;

	len = str_len(s1) + str_len(s2);
	dest = malloc((len + 1) * sizeof(char));
	i = 0;
	while (*s1)
	{
		dest[i] = *s1;
		s1++;
		i++;
	}
	while (*s2)
	{
		dest[i] = *s2;
		s2++;
		i++;
	}
	dest[i] = 0;
	return (dest);
}

/*
 * Returns index where strings differ.
 */
size_t	str_match_until(char *s1, char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (i);
}

/*
 * Finds first occurrence of character in string.
 */
char	*str_char(char *s, char c)
{
	while (*s && *s != c)
		s++;
	if (*s == c)
		return (s);
	return (NULL);
}
