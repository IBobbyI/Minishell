/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:46:46 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "parsing.h"
#include "types.h"
#include "helpers.h"
#include "constants.h"

/*
 * Checks if the character is the start of an operator.
 */
int	is_operator_start(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

/*
 * Appends a character to the current token, reallocating if needed.
 */
void	append_char_to_token(char **token, char c)
{
	size_t	len;
	char	*new_token;

	if (!*token)
	{
		*token = malloc(2 * sizeof(char));
		if (!*token)
			return ;
		(*token)[0] = c;
		(*token)[1] = '\0';
		return ;
	}
	len = str_len(*token);
	new_token = malloc(sizeof(char) * (len + 2));
	if (!new_token)
		return ;
	str_cpy(new_token, *token);
	new_token[len] = c;
	new_token[len + 1] = '\0';
	free(*token);
	*token = new_token;
}

/*
 * Creates a new string list node.
 */
t_strlist	*create_token(t_strlist **head, char *value,
	t_operator type)
{
	t_strlist	*new_node;
	t_strlist	*current;

	new_node = malloc(sizeof(t_strlist));
	if (!new_node)
		return (NULL);
	new_node->value = value;
	new_node->type = type;
	new_node->next = NULL;
	if (!*head)
		*head = new_node;
	else
	{
		current = *head;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
	return (new_node);
}

/*
 * Initializes the lexer state structure.
 */
t_lexer_state	*init_lexer_state(void)
{
	t_lexer_state	*state;

	state = malloc(sizeof(t_lexer_state));
	if (!state)
		return (NULL);
	state->token_list = NULL;
	state->current_token = NULL;
	state->token_type = WORD;
	state->i = 0;
	state->state = NORMAL;
	return (state);
}

/*
 * Creates an operator token and advances the index.
 */
void	create_operator_token(t_lexer_state *state, char *op,
	int len, t_operator type)
{
	create_token(&state->token_list, str_dup(op, len), type);
	state->i += len;
}
