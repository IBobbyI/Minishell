/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 11:31:21 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 18:28:55 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <signal.h>

#include "execution.h"
#include "types.h"
#include "helpers.h"
#include "builtins.h"
#include "environment.h"
#include "main.h"
#include "error.h"
#include "constants.h"
#include "command.h"

/*
 * Executes builtin if present, otherwise prepares for execve.
 */
static void	execute_builtin_or_external(t_context *ctxt, t_command *command,
		t_child_memory *memory)
{
	t_builtin	*builtin;
	int			status;

	builtin = get_builtin(command->argv->value);
	if (builtin)
	{
		status = builtin(ctxt, command, memory);
		command->exit_status = status;
		free_child_memory(memory);
		exit(status);
	}
}

/*
 * Sets up execve for command execution.
 */
void	setup_execve(t_context *ctxt, t_command *command, char **argv,
				t_child_memory *memory)
{
	exit_if_empty(command, memory);
	remove_quotes(command->argc, command->argv);
	remove_empty_args(command);
	execute_builtin_or_external(ctxt, command, memory);
	if (!command->path)
		exit_not_found_cmd(command, memory);
	argv = strlist_to_array(command->argv, command->argc, dup_without_quotes);
	update_envp(ctxt);
	execve(command->path, argv, ctxt->envp);
	map_errno_and_exit(command, argv, memory);
}

/*
 * Executes child branch of fork.
 */
static void	child_branch(t_context *ctxt, t_command *commands, size_t ci,
						t_child_memory *child_memory)
{
	if (!setup_command_io(ctxt, commands + ci)
		&& !apply_command_io(commands + ci))
	{
		reset_signals_for_child();
		setup_execve(ctxt, commands + ci, NULL, child_memory);
	}
	free_child_memory(child_memory);
	exit(EX_GENERAL);
}

/*
 * Executes a single command.
 */
int	execute_command(t_context *ctxt, t_command *commands, size_t ci,
												t_child_memory *child_memory)
{
	commands[ci].pid = fork();
	if (commands[ci].pid < 0)
		return (on_fork_error(commands, ci));
	if (commands[ci].pid == 0)
		child_branch(ctxt, commands, ci, child_memory);
	if (ci)
		close_command_io(commands + ci - 1, 1, 1);
	return (EX_OK);
}

/*
 * Executes all commands in pipeline.
 */
int	execute_commands(t_context *ctxt, t_command *commands, t_strlist *input)
{
	size_t			i;
	t_child_memory	child_memory;
	int				result;

	get_child_memory(&child_memory, ctxt, commands, input);
	i = 0;
	while (commands[i].argc >= 0)
	{
		result = process_single_command(ctxt, commands, i, &child_memory);
		if (result)
			break ;
		i++;
	}
	cleanup_command_pipes(commands, 0);
	wait_for_commands(ctxt, commands);
	return (EX_OK);
}
