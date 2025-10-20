/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_list_extra.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:02:36 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/17 10:46:29 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>

#include "types.h"
#include "helpers.h"

/*
 * Removes element from list and returns its value.
 */
char	*strlist_remove(t_strlist **e)
{
	t_strlist	*tail;
	char		*value;

	value = (*e)->value;
	tail = (*e)->next;
	free((*e));
	(*e) = tail;
	return (value);
}

/*
 * Inserts a sublist after element e.
 */
void	strlist_insert_sublist(t_strlist *e, t_strlist *sublist)
{
	t_strlist	*tail;

	if (!sublist)
		return ;
	tail = e->next;
	strlist_add_back(&sublist, tail);
	e->next = sublist;
}

/* Cuts the element of a list at 'start' and 'end',
 * resulting in it being cut into three or two elements.
 */
t_strlist	*strlist_split_word(t_strlist *e, size_t start, size_t end)
{
	t_strlist	*start_e;
	t_strlist	*end_e;

	end_e = NULL;
	start_e = NULL;
	if (str_len(e->value) > ++end)
		end_e = strlist_new(str_dup(e->value + end, str_len(e->value) - end));
	if (start > 0)
	{
		start_e = strlist_new(str_dup(e->value + start, end - start));
		e->value[start] = '\0';
	}
	else
		e->value[end] = '\0';
	if (start_e)
	{
		start_e->next = end_e;
		strlist_insert_sublist(e, start_e);
		return (start_e);
	}
	else if (end_e)
		strlist_insert_sublist(e, end_e);
	return (e);
}

/*
 * Converts string list to array.
 */
char	**strlist_to_array(t_strlist *e, size_t size, char *(*creator)(char *))
{
	char	**array;
	size_t	i;

	if (size == (size_t)-1)
		size = strlist_size(e);
	array = malloc((size + 1) * sizeof(char *));
	i = 0;
	while (e && i < size)
	{
		if (creator)
			array[i++] = creator(e->value);
		else
			array[i++] = str_dup(e->value, -1);
		e = e->next;
	}
	array[size] = NULL;
	return (array);
}

/*
 * Creates a string list from a null-terminated array of strings.
 * Each array element becomes a new node in the list.
 */
t_strlist	*strlist_from_array(char **array)
{
	t_strlist	*word_list;
	t_strlist	*last;
	size_t		i;

	if (!array[0])
		return (NULL);
	word_list = strlist_new(str_dup(array[0], -1));
	last = word_list;
	i = 1;
	while (array[i])
	{
		last->next = strlist_new(str_dup(array[i], -1));
		last = last->next;
		i++;
	}
	last->next = NULL;
	return (word_list);
}
