/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:14:15 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 14:15:53 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/wait.h>

#include "execution.h"

/*
 * Gets exit status from child process.
 */
static int	child_exit_status(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (EX_GENERAL);
}

/*
 * Waits for one command and stores exit status.
 */
static void	wait_one_and_store(t_context *ctxt, t_command *cmd)
{
	int	status;

	if (!cmd->pid)
		return ;
	if (waitpid(cmd->pid, &status, 0) > 0)
	{
		cmd->exit_status = child_exit_status(status);
		ctxt->last_exit_status = cmd->exit_status;
	}
}

/*
 * Waits for all commands to finish.
 */
int	wait_for_commands(t_context *ctxt, t_command *commands)
{
	size_t	i;

	i = 0;
	while (commands[i].argc > 0)
	{
		if (commands[i].pid)
			wait_one_and_store(ctxt, &commands[i]);
		i++;
	}
	return (EX_OK);
}
