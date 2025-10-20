/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_states.c                                     :+:      :+:    :+:   */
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
 * Processes characters in normal state.
 */
void	handle_normal_state(t_lexer_state *state, char *input)
{
	if (is_space(input[state->i]))
	{
		handle_space_in_normal(state);
		return ;
	}
	if (is_quote(input[state->i]))
	{
		handle_quote_in_normal(state, input);
		return ;
	}
	if (is_operator_start(input[state->i]))
	{
		handle_operator(state, input);
		return ;
	}
	append_char_to_token(&state->current_token, input[state->i]);
	state->i++;
}

/*
 * Processes characters in single quote state.
 */
void	handle_single_quote_state(t_lexer_state *state, char *input)
{
	if (input[state->i] == '\'')
	{
		append_char_to_token(&state->current_token, input[state->i]);
		state->state = NORMAL;
		state->i++;
		return ;
	}
	append_char_to_token(&state->current_token, input[state->i]);
	state->i++;
}

/*
 * Processes characters in double quote state.
 */
void	handle_double_quote_state(t_lexer_state *state, char *input)
{
	if (input[state->i] == '\"')
	{
		append_char_to_token(&state->current_token, input[state->i]);
		state->state = NORMAL;
		state->i++;
		return ;
	}
	append_char_to_token(&state->current_token, input[state->i]);
	state->i++;
}
