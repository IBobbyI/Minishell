/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_single.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:17:35 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 14:18:53 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "command.h"
#include "constants.h"

static void	handle_single_redirs(t_context *ctxt, t_command *commands, size_t i)
{
	int	status;

	status = setup_command_io(ctxt, commands + i);
	if (!status)
	{
		close_command_io(commands + i, 1, 1);
		commands[i].exit_status = EX_OK;
		ctxt->last_exit_status = EX_OK;
	}
	else
	{
		commands[i].exit_status = status;
		ctxt->last_exit_status = commands[i].exit_status;
	}
	if (i)
		close_command_io(commands + i - 1, 1, 1);
}

/*
 * Processes a single command in the pipeline.
 */
int	process_single_command(t_context *ctxt, t_command *commands,
	size_t i, t_child_memory *child_memory)
{
	int	run_builtin_status;

	if (commands[i].argc == 0 && commands[i].redirections)
	{
		handle_single_redirs(ctxt, commands, i);
		return (EX_OK);
	}
	if (commands[i + 1].argc > 0)
		pipe_commands(commands, i);
	run_builtin_status = run_builtin(ctxt, commands, i, child_memory);
	if (run_builtin_status > 0)
		return (EX_GENERAL);
	if (run_builtin_status < 0
		&& execute_command(ctxt, commands, i, child_memory))
		return (EX_GENERAL);
	return (EX_OK);
}
