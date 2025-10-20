/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 09:49:18 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 17:26:46 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "types.h"
#include "helpers.h"
#include "environment.h"

/*
 * Initializes the context.
 * Reads my_pid from /proc/self/stat.
 * Loads the environment from envp.
 * Sets last_exit_status to 0.
 */
void	init_context(t_context *ctxt, int ac, char **av, char **envp)
{
	ctxt->my_pid = read_first_word("/proc/self/stat", 10);
	load_env(ctxt, envp);
	ctxt->last_exit_status = 0;
	if (ac > 1 && av[1] != NULL && (av[1][0] == 'C' || av[1][0] == 'c'))
		ctxt->custom = 1;
	else
		ctxt->custom = 0;
}

/*
 * Initializes a command structure.
 */
void	command_init(t_command *command)
{
	command->argc = 0;
	command->argv = NULL;
	command->path = NULL;
	command->io_fds[0] = STDIN_FILENO;
	command->io_fds[1] = STDOUT_FILENO;
	command->redirections = NULL;
	command->pipe_ends_to_close[0] = 0;
	command->pipe_ends_to_close[1] = 0;
	command->pid = 0;
	command->exit_status = 0;
}
