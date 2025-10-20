/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:54:55 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 18:28:32 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include <errno.h>
#include <sys/stat.h>
#include <stdlib.h>

#include "execution.h"
#include "constants.h"
#include "helpers.h"
#include "error.h"

/*
 * Exits child process for empty command.
 */
void	exit_empty_command(t_child_memory *memory)
{
	free_child_memory(memory);
	exit(EX_OK);
}

/*
 * Exits child process for not found command.
 */
void	exit_not_found_cmd(t_command *cmd, t_child_memory *memory)
{
	(void)error_cmd_not_found(cmd->argv->value);
	free_child_memory(memory);
	exit(EX_NOT_FOUND);
}

/*
 * Exits if command is empty.
 */
void	exit_if_empty(t_command *command, t_child_memory *memory)
{
	t_strlist	*arg;
	bool		is_empty;

	is_empty = true;
	arg = command->argv;
	while (arg)
	{
		if (arg->value && *arg->value)
		{
			is_empty = false;
			break ;
		}
		arg = arg->next;
	}
	if (is_empty)
		exit_empty_command(memory);
}

/*
 * Exits child process for execution error.
 */
void	map_errno_and_exit(t_command *cmd, char **argv,
								t_child_memory *memory)
{
	struct stat	st;

	handle_exec_error(cmd);
	if (errno == EACCES)
	{
		if (cmd->path && stat(cmd->path, &st) == 0 && S_ISDIR(st.st_mode))
		{
			free_child_and_argv(memory, argv);
			exit(EX_CANNOT_EXEC);
		}
		free_child_and_argv(memory, argv);
		exit(EX_CANNOT_EXEC);
	}
	if (errno == ENOENT || errno == EISDIR)
	{
		free_child_and_argv(memory, argv);
		if (errno == EISDIR)
			exit(EX_CANNOT_EXEC);
		exit(EX_NOT_FOUND);
	}
	free_child_and_argv(memory, argv);
	exit(EX_GENERAL);
}
