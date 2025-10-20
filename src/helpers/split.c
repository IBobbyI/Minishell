/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:17:59 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 14:50:35 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "constants.h"
#include "helpers.h"

/*			String helper move for norm			*/
/*
 * Checks if string contains any quotes.
 */
int	has_quotes(char *s)
{
	if (!s)
		return (EX_OK);
	while (*s)
	{
		if (is_quote(*s))
			return (EX_GENERAL);
		s++;
	}
	return (EX_OK);
}

/*			String helper move for norm			*/
/*
 * Duplicates a string up to n characters.
 */
static char	*strn_dup(char *s, size_t n)
{
	size_t	i;
	char	*new;

	i = 0;
	if (n == 0)
		return (NULL);
	new = malloc(sizeof(char) * (n + 1));
	if (new == 0)
		return (NULL);
	while (i < n)
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

/*
 * Frees a string array and returns NULL.
 */
static char	**free_all(char **list)
{
	size_t	i;

	i = 0;
	while (list[i])
	{
		free(list[i]);
		i++;
	}
	free(list);
	return (NULL);
}

/*
 * Counts the number of words in string separated by c.
 */
static size_t	count_words(char *s, char c)
{
	size_t	count;
	size_t	i;

	i = 0;
	count = 0;
	while (s[i] != '\0')
	{
		if ((i == 0 && s[i] != c)
			|| (s[i] == c && s[i + 1] != '\0' && s[i + 1] != c))
			count++;
		i++;
	}
	return (count);
}

/*
 * Splits a string into an array of substrings using a delimiter.
 * Allocates memory for the array and each substring.
 */
char	**split(char *s, char c)
{
	char	**tab;
	size_t	i;
	size_t	k;
	size_t	save;

	i = 0;
	k = 0;
	tab = malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!tab)
		return (NULL);
	while (i < count_words(s, c) && s[k] != '\0')
	{
		while (s[k] == c)
			k++;
		save = k;
		while (s[k] != c && s[k] != '\0')
			k++;
		tab[i] = strn_dup(&s[save], k - save);
		if (tab[i++] == 0)
			return (free_all(tab));
	}
	tab[i] = NULL;
	return (tab);
}
