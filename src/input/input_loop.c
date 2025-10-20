/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_loop.c                                       :+:      :+:    :+:   */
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

static int	handle_sigint(void)
{
	if (g_signal == SIGINT)
	{
		rl_replace_line("", 0);
		printf("\r\n");
		rl_on_new_line();
		rl_redisplay();
		return (EX_GENERAL);
	}
	return (EX_OK);
}

static void	process_input_iteration(t_context *ctxt, t_strlist **input,
		t_strlist **tokens, t_command **commands)
{
	if (is_input_empty(*input))
	{
		cleanup_input(input);
		return ;
	}
	*tokens = get_tokens(*input);
	if (!*tokens)
	{
		cleanup_input(input);
		return ;
	}
	process_tokens(ctxt, *tokens);
	*commands = parse_and_process_commands(tokens);
	rl_signal_event_hook = NULL;
	execute_if_commands(ctxt, *commands, *input);
	if (g_signal == SIGINT)
	{
		ctxt->last_exit_status = EX_SIGINT;
		g_signal = 0;
	}
	rl_signal_event_hook = handle_sigint;
	cleanup_input(input);
	cleanup_tokens(tokens);
}

/*
 * Main input loop: reads input, processes it, executes commands.
 */
void	input_loop(t_context *ctxt)
{
	t_strlist	*input;
	t_strlist	*tokens;
	t_command	*commands;

	rl_signal_event_hook = handle_sigint;
	while (!readinput(&input, ctxt))
		process_input_iteration(ctxt, &input, &tokens, &commands);
}
