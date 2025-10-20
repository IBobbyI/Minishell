/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 12:53:54 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:48:54 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "types.h"
#include "helpers.h"

/*
 * Creates a new string list node.
 */
t_strlist	*strlist_new(char *value)
{
	t_strlist	*new;

	new = malloc(sizeof(t_strlist));
	if (new)
	{
		new->value = value;
		new->next = NULL;
	}
	return (new);
}

/*
 * Returns the size of the string list.
 */
int	strlist_size(t_strlist *lst)
{
	int	size;

	size = 0;
	while (lst)
	{
		size++;
		lst = lst->next;
	}
	return (size);
}

/*
 * Adds a new node to the end of the list.
 */
void	strlist_add_back(t_strlist **lst, t_strlist *new)
{
	t_strlist	**crs;

	crs = lst;
	while (*crs)
		crs = &((*crs)->next);
	*crs = new;
}

/*
 * Deletes a node from the list.
 */
void	strlist_delete(t_strlist **e)
{
	t_strlist	*tail;

	tail = (*e)->next;
	free((*e)->value);
	free((*e));
	(*e) = tail;
}

/*
 * Deletes all nodes in the string list and frees their values.
 * Sets the list pointer to NULL.
 */
void	strlist_delete_all(t_strlist **lst)
{
	t_strlist	*l;
	t_strlist	*tmp;

	l = *lst;
	*lst = NULL;
	while (l)
	{
		free(l->value);
		tmp = l;
		l = l->next;
		free(tmp);
	}
}
