/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_io.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:27:49 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:45:19 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "types.h"
#include "helpers.h"
#include "execution.h"
#include "error.h"
#include "redirections.h"
#include "constants.h"

/*
 * Closes input and output file descriptors for command.
 */
int	close_command_io(t_command *command, int close_in, int close_out)
{
	int	status;

	status = 0;
	if (close_in && command->io_fds[0] != STDIN_FILENO)
	{
		if (close(command->io_fds[0]) < 0)
		{
			(void)error_syscall((char *)"close");
			status |= 1;
		}
		command->io_fds[0] = STDIN_FILENO;
	}
	if (close_out && command->io_fds[1] != STDOUT_FILENO)
	{
		if (close(command->io_fds[1]) < 0)
		{
			(void)error_syscall((char *)"close");
			status |= 1;
		}
		command->io_fds[1] = STDOUT_FILENO;
	}
	return (status);
}

/*
 * Cleans up pipe ends to close for all commands.
 */
void	cleanup_command_pipes(t_command *commands, size_t i)
{
	while (commands[i].argc > 0)
	{
		if (commands[i].pipe_ends_to_close[0] > 2)
			close(commands[i].pipe_ends_to_close[0]);
		if (commands[i].pipe_ends_to_close[1] > 2)
			close(commands[i].pipe_ends_to_close[1]);
		commands[i].pipe_ends_to_close[0] = 0;
		commands[i].pipe_ends_to_close[1] = 0;
		i++;
	}
}

/*
 * Sets up I/O for command.
 * open/create files and set command->io_fds[...] accordingly
 */
int	setup_command_io(t_context *ctxt, t_command *command)
{
	int	status;

	status = 0;
	if (command->redirections)
	{
		status = process_redirections(ctxt, command);
		if (status)
			return (status);
	}
	return (status);
}

/*
 * Applies I/O redirections for command.
 */
int	apply_command_io(t_command *command)
{
	if (command->io_fds[0] != STDIN_FILENO
		&& dup2_and_close(command->io_fds[0], STDIN_FILENO) < 0)
		return (EX_GENERAL);
	command->io_fds[0] = STDIN_FILENO;
	if (command->io_fds[1] != STDOUT_FILENO
		&& dup2_and_close(command->io_fds[1], STDOUT_FILENO) < 0)
		return (EX_GENERAL);
	command->io_fds[1] = STDOUT_FILENO;
	if (command->pipe_ends_to_close[0])
	{
		if (close(command->pipe_ends_to_close[0]) < 0)
			return (EX_GENERAL);
		command->pipe_ends_to_close[0] = 0;
	}
	if (command->pipe_ends_to_close[1])
	{
		if (close(command->pipe_ends_to_close[1]) < 0)
			return (EX_GENERAL);
		command->pipe_ends_to_close[1] = 0;
	}
	return (EX_OK);
}

/*
 * Creates pipe between two commands.
 */
int	pipe_commands(t_command *commands, size_t command_index)
{
	int	pipefd[2];

	if (pipe(pipefd))
	{
		error_syscall((char *)"pipe");
		return (EX_GENERAL);
	}
	commands[command_index + 0].io_fds[1] = pipefd[1];
	commands[command_index + 0].pipe_ends_to_close[0] = pipefd[0];
	if (commands[command_index + 1].io_fds[0] != STDIN_FILENO)
		close(commands[command_index + 1].io_fds[0]);
	commands[command_index + 1].io_fds[0] = pipefd[0];
	commands[command_index + 1].pipe_ends_to_close[1] = pipefd[1];
	return (EX_OK);
}
