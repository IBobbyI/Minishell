/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_extra.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:16:17 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:21:55 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>

#include "constants.h"
#include "helpers.h"

int	is_numeric(const char *s)
{
	size_t	i;

	i = 0;
	if (!s || !*s)
		return (EX_OK);
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i] || !is_num((unsigned char)s[i]))
		return (EX_OK);
	while (s[i])
	{
		if (!is_num((unsigned char)s[i]))
			return (EX_OK);
		i++;
	}
	return (EX_GENERAL);
}

/*
 * Removes quotes from string.
 */
char	*unquote_all(const char *s)
{
	size_t	i;
	size_t	j;
	size_t	len;
	char	*out;

	if (!s)
		return (NULL);
	len = str_len((char *)s);
	out = (char *)malloc(len + 1);
	if (!out)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i])
	{
		if (s[i] != '\'' && s[i] != '\"')
			out[j++] = s[i];
		i++;
	}
	out[j] = '\0';
	return (out);
}
