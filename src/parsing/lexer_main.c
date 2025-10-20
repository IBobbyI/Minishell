/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 15:46:46 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "constants.h"
#include "helpers.h"
#include "parsing.h"
#include "types.h"

/*
 * Finalizes any remaining token.
 */
static void	finalize_tokens(t_lexer_state *state)
{
	if (state->current_token)
		create_token(&state->token_list, state->current_token,
			state->token_type);
}

/*
 * Processes the input string through the lexer states.
 */
static void	process_input(t_lexer_state *state, char *input)
{
	while (input[state->i])
	{
		if (state->state == NORMAL)
			handle_normal_state(state, input);
		else if (state->state == IN_SINGLE_QUOTE)
			handle_single_quote_state(state, input);
		else if (state->state == IN_DOUBLE_QUOTE)
			handle_double_quote_state(state, input);
	}
	finalize_tokens(state);
}

/*
 * Tokenizes the input string into a list of tokens.
 */
t_strlist	*lexer(char *input)
{
	t_lexer_state	*state;
	t_strlist		*result;

	if (!input)
		return (NULL);
	state = init_lexer_state();
	if (!state)
		return (NULL);
	process_input(state, input);
	if (state->state != NORMAL)
	{
		strlist_delete_all(&state->token_list);
		free(state);
		return (NULL);
	}
	result = state->token_list;
	free(state);
	return (result);
}
