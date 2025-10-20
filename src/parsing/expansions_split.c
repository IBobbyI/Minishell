/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_split.c                                 :+:      :+:    :+:   */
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
 * Splits an expanded token into multiple tokens on unquoted spaces
 */
static void	handle_char_in_split(char *value, t_split_state *state)
{
	if (value[state->i] == '\'' && !state->in_double)
	{
		state->in_single = !state->in_single;
		append_char_to_token(&state->current_token, value[state->i]);
	}
	else if (value[state->i] == '\"' && !state->in_single)
	{
		state->in_double = !state->in_double;
		append_char_to_token(&state->current_token, value[state->i]);
	}
	else if (is_space(value[state->i]) && !state->in_single
		&& !state->in_double)
	{
		if (state->current_token)
		{
			create_token(&state->token_list, state->current_token, WORD);
			state->current_token = NULL;
		}
	}
	else
	{
		append_char_to_token(&state->current_token, value[state->i]);
	}
	state->i++;
}

/*
 * Processes the value for splitting.
 */
static void	process_split_loop(char *value, t_split_state *state)
{
	while (value[state->i])
		handle_char_in_split(value, state);
}

/*
 * Splits an expanded token into multiple tokens on unquoted spaces.
 */
t_strlist	*split_expanded_token(char *value)
{
	t_split_state	state;

	if (!value)
		return (NULL);
	state.token_list = NULL;
	state.current_token = NULL;
	state.i = 0;
	state.in_single = 0;
	state.in_double = 0;
	process_split_loop(value, &state);
	if (state.current_token)
		create_token(&state.token_list, state.current_token, WORD);
	return (state.token_list);
}
