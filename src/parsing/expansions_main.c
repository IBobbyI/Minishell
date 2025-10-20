/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_main.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 19:08:14 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "environment.h"
#include "helpers.h"
#include "parsing.h"
#include "types.h"
#include "constants.h"

/*
 * Handles the list after splitting.
 */
static void	handle_split_list(t_strlist *node, t_strlist *split_list)
{
	t_strlist	*old_next;
	t_strlist	*tail;

	if (!split_list)
		return ;
	old_next = node->next;
	free(node->value);
	node->value = split_list->value;
	split_list->value = NULL;
	if (split_list->next)
	{
		node->next = split_list->next;
		tail = node->next;
		while (tail->next)
			tail = tail->next;
		tail->next = old_next;
	}
	else
	{
		node->next = old_next;
	}
	free(split_list);
}

/*
 * Expands variables in a single node.
 */
static void	expand_in_node(t_context *ctxt, t_strlist **tokens, t_strlist *node)
{
	t_expansion_state	state;
	t_strlist			*split_list;

	(void)tokens;
	if (!node || !node->value || node->type != WORD)
		return ;
	state.i = 0;
	state.in_single = 0;
	state.in_double = 0;
	process_expansion_loop(ctxt, node, &state);
	split_list = split_expanded_token(node->value);
	if (split_list)
		handle_split_list(node, split_list);
}

/*
 * Performs expansions on all tokens.
 */
void	perform_expansions(t_context *ctxt, t_strlist *tokens)
{
	t_strlist	*current;
	t_strlist	*next;

	current = tokens;
	while (current)
	{
		next = current->next;
		expand_in_node(ctxt, &tokens, current);
		current = next;
	}
}
