/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_builtin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:14:24 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/23 17:34:45 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>

#include "builtins.h"
#include "constants.h"
#include "execution.h"
#include "helpers.h"
#include "types.h"
#include "command.h"

/*
 * Checks if the command is a builtin that can be run.
 */
static int	is_builtin_command(t_command *commands, size_t ci)
{
	if (!commands[ci].argc || ci > 0 || commands[ci + 1].argc > 0)
		return (EX_OK);
	return (EX_GENERAL);
}

/*
 * Prepares the builtin command by removing quotes and saving std if needed.
 */
// Was first line of below function
// remove_quotes(commands[ci].argc, commands[ci].argv);
static void	prepare_builtin(t_command *commands, size_t ci, int *std_backup,
		t_builtin **builtin)
{
	*builtin = get_builtin(commands[ci].argv->value);
	if (*builtin && *builtin != builtin_exit)
	{
		init_std(std_backup);
		save_std(std_backup);
	}
}

/*
 * Executes the builtin command with IO setup.
 */
static int	execute_builtin(t_context *ctxt, t_command *cmd,
		t_child_memory *child_memory, t_builtin *builtin)
{
	if (setup_command_io(ctxt, cmd) || apply_command_io(cmd))
	{
		cmd->exit_status = EX_GENERAL;
		ctxt->last_exit_status = cmd->exit_status;
		close_command_io(cmd, 1, 1);
		return (EX_GENERAL);
	}
	cmd->exit_status = builtin(ctxt, cmd, child_memory);
	ctxt->last_exit_status = cmd->exit_status;
	close_command_io(cmd, 1, 1);
	return (EX_OK);
}

/*
 * Cleans up after builtin execution.
 */
static void	cleanup_builtin(t_command *commands, size_t ci, int *std_backup,
		t_builtin *builtin)
{
	if (builtin && builtin != builtin_exit)
		restore_std(std_backup);
	if (ci)
		close_command_io(commands + ci - 1, 1, 1);
}

/*
 * Runs builtin command if applicable.
 */
int	run_builtin(t_context *ctxt, t_command *commands, size_t ci,
		t_child_memory *child_memory)
{
	t_builtin	*builtin;
	int			std_backup[3];
	int			result;

	if (!is_builtin_command(commands, ci))
		return (-1);
	prepare_builtin(commands, ci, std_backup, &builtin);
	if (!builtin)
		return (-1);
	result = execute_builtin(ctxt, commands + ci, child_memory, builtin);
	cleanup_builtin(commands, ci, std_backup, builtin);
	return (result);
}
