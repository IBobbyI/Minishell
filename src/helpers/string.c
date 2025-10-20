/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 21:37:33 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:07:32 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>

#include "helpers.h"
#include "constants.h"

/*
 * Returns the length of the string.
 */
size_t	str_len(char *s)
{
	size_t	len;

	len = 0;
	if (!s || !*s)
		return (len);
	while (s[len])
		len++;
	return (len);
}

/*
 * Duplicates a string up to len characters.
 */
char	*str_dup(char *s, size_t len)
{
	char	*copy;

	if (len == (size_t)-1)
		len = str_len(s);
	copy = malloc((len + 1) * sizeof(char));
	copy[len] = '\0';
	while (len--)
		copy[len] = s[len];
	return (copy);
}

/*
 * Checks if string starts with prefix.
 * If it doesn't, returns 0. Otherwise, returns index
 * of the first character after the prefix in 's'.
 * Note that for this reason, a zero is always
 * returned for an empty prefix. */
int	str_has_prefix(char *s, char *prefix)
{
	size_t	i;

	i = 0;
	while (prefix[i] && s[i] && prefix[i] == s[i])
		i++;
	if (prefix[i])
		return (EX_OK);
	else
		return (i);
}

/*
 * Replaces a region in string with sub.
 */
void	str_replace_region(char **src, char *sub, size_t start, size_t end)
{
	char	*new;
	size_t	src_size;
	size_t	sub_size;
	size_t	new_size;
	size_t	i;

	src_size = str_len((*src));
	sub_size = str_len(sub);
	new_size = (src_size - (end - start + 1) + sub_size);
	new = malloc((new_size + 1) * sizeof(char));
	i = 0;
	while (i < start)
	{
		new[i] = (*src)[i];
		i++;
	}
	while (*sub)
		new[i++] = *sub++;
	while (i <= new_size)
	{
		new[i] = (*src)[(end - start + 1) - sub_size + i];
		i++;
	}
	free((*src));
	(*src) = new;
}

/*
 * Trims leading and trailing spaces from string.
 */
void	str_trim(char *s)
{
	size_t	shift;
	size_t	i;

	if (!*s)
		return ;
	i = str_len(s) - 1;
	while (i && is_space(s[i]))
		i--;
	s[i + 1] = '\0';
	shift = 0;
	while (is_space(s[shift]))
		shift++;
	if (!shift)
		return ;
	i = 0;
	while (s[i + shift])
	{
		s[i] = s[i + shift];
		i++;
	}
	s[i] = '\0';
}
