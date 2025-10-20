/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_handlers.c                                   :+:      :+:    :+:   */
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
 * Handles operator characters by creating tokens.
 */
void	handle_operator(t_lexer_state *state, char *input)
{
	if (state->current_token)
	{
		create_token(&state->token_list, state->current_token,
			state->token_type);
		state->current_token = NULL;
	}
	if (str_has_prefix(input + state->i, ">>"))
		create_operator_token(state, ">>", 2, APPEND);
	else if (str_has_prefix(input + state->i, "<<"))
		create_operator_token(state, "<<", 2, HEREDOC);
	else if (input[state->i] == '|')
		create_operator_token(state, "|", 1, PIPE);
	else if (input[state->i] == '<')
		create_operator_token(state, "<", 1, IN);
	else if (input[state->i] == '>')
		create_operator_token(state, ">", 1, OUT);
}

/*
 * Handles spaces in normal state, finalizing current token.
 */
void	handle_space_in_normal(t_lexer_state *state)
{
	if (state->current_token)
	{
		create_token(&state->token_list, state->current_token,
			state->token_type);
		state->current_token = NULL;
		state->token_type = WORD;
	}
	state->i++;
}

/*
 * Handles quote characters in normal state, changing state.
 */
void	handle_quote_in_normal(t_lexer_state *state, char *input)
{
	append_char_to_token(&state->current_token, input[state->i]);
	if (input[state->i] == '\'')
		state->state = IN_SINGLE_QUOTE;
	else if (input[state->i] == '\"')
		state->state = IN_DOUBLE_QUOTE;
	state->i++;
}
