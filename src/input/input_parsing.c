/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 17:26:23 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <signal.h>
#include <stdbool.h>

#include "constants.h"
#include "execution.h"
#include "helpers.h"
#include "input.h"
#include "main.h"
#include "parsing.h"
#include "types.h"

/*
 * Tokenizes the input string using the lexer.
 */
t_strlist	*get_tokens(t_strlist *input)
{
	return (lexer(input->value));
}

/*
 * Performs expansions on the tokens.
 */
void	process_tokens(t_context *ctxt, t_strlist *tokens)
{
	perform_expansions(ctxt, tokens);
}

/*
 * Parses tokens into commands and dequotes them.
 */
t_command	*parse_and_process_commands(t_strlist **tokens)
{
	t_command	*commands;

	commands = parse_commands(tokens);
	if (commands)
		dequote_and_concat(commands);
	return (commands);
}
