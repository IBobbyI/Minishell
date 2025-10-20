/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_array.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:47:53 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/11 14:39:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "helpers.h"

/*
 * Returns the size of a null-terminated string array.
 */
size_t	strarray_size(char **array)
{
	size_t	i;

	i = 0;
	while (array[i])
		i++;
	return (i);
}

/*
 * Frees all strings in array and the array itself.
 */
void	strarray_delete_all(char **array)
{
	size_t	i;

	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

/*
 * Duplicates a string array.
 */
char	**strarray_dup(char **array)
{
	char	**new;
	size_t	size;
	size_t	i;

	size = strarray_size(array);
	new = malloc((size + 1) * sizeof(char *));
	i = 0;
	while (i < size)
	{
		new[i] = str_dup(array[i], -1);
		i++;
	}
	new[i] = NULL;
	return (new);
}
