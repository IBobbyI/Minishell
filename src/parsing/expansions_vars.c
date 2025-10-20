/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_vars.c                                  :+:      :+:    :+:   */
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
 * Expands special variables like $?, $$, and numeric args.
 */
int	expand_special(t_context *ctxt, char **value, size_t *start)
{
	char	exit_code[4];

	if ((*value)[*start + 1] == '?')
	{
		write_exit_code(ctxt->last_exit_status, exit_code);
		str_replace_region(value, exit_code, *start, *start + 1);
		(*start)++;
		return (EX_OK);
	}
	if ((*value)[*start + 1] == '$')
	{
		str_replace_region(value, ctxt->my_pid, *start, *start + 1);
		(*start) += str_len(ctxt->my_pid);
		return (EX_OK);
	}
	if (is_num((*value)[*start + 1]))
	{
		while (is_num((*value)[*start + 1]))
			(*start)++;
		return (EX_OK);
	}
	return (EX_GENERAL);
}

/*
 * Expands an environment variable reference like $NAME.
 */
int	expand_variable(t_context *ctxt, char **value, size_t *start)
{
	char	*varname;
	char	*varval;
	size_t	end;

	if (!is_varname((*value)[*start + 1]))
		return (EX_GENERAL);
	(*start)++;
	end = *start;
	while (is_varname((*value)[end]))
		end++;
	varname = str_dup((*value) + *start, end - *start);
	varval = get_env(ctxt, varname);
	str_replace_region(value, varval, *start - 1, end - 1);
	free(varname);
	*start += str_len(varval) - 1;
	return (EX_OK);
}

/*
 * Processes the node value for expansions.
 */
void	process_expansion_loop(t_context *ctxt, t_strlist *node,
		t_expansion_state *state)
{
	while (node->value[state->i])
	{
		if (node->value[state->i] == '\'' && !state->in_double)
			state->in_single = !state->in_single;
		else if (node->value[state->i] == '\"' && !state->in_single)
			state->in_double = !state->in_double;
		else if (node->value[state->i] == '$' && !state->in_single)
		{
			if (!expand_special(ctxt, &node->value, &state->i))
				continue ;
			if (!expand_variable(ctxt, &node->value, &state->i))
				continue ;
		}
		state->i++;
	}
}
