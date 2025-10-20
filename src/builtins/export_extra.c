/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_extra.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 10:02:11 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 12:29:53 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "helpers.h"
#include "error.h"
#include "constants.h"

/*
 * Prints invalid identifier error.
 */
void	print_invalid_identifier(char *arg)
{
	(void)error_invalid_identifier((char *)"export", arg);
}

/*
 * Writes escaped value for export.
 */
void	write_escaped_value(char *s)
{
	size_t	i;

	write(1, "\"", 1);
	i = 0;
	while (s[i])
	{
		if (s[i] == '\\' || s[i] == '"' || s[i] == '$')
			write(1, "\\", 1);
		write(1, &s[i], 1);
		i++;
	}
	write(1, "\"", 1);
}

/*
 * Compares two strings.
 */
int	str_cmp(const char *a, const char *b)
{
	size_t	i;

	i = 0;
	while (a[i] && b[i] && a[i] == b[i])
		i++;
	return ((unsigned char)a[i] - (unsigned char)b[i]);
}

/*
 * Sorts string array alphabetically.
 */
void	sort_strarray(char **arr)
{
	size_t	i;
	size_t	j;
	char	*tmp;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		j = i + 1;
		while (arr[j])
		{
			if (str_cmp(arr[i], arr[j]) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

/*
 * Parses identifier name length.
 */
int	ident_parse_name_len(const char *s, size_t *name_len)
{
	size_t	i;

	if (!s || !s[0] || is_num(s[0]) || !is_varname(s[0]))
		return (EX_OK);
	i = 1;
	while (s[i] && is_varname(s[i]))
		i++;
	*name_len = i;
	return (EX_GENERAL);
}
