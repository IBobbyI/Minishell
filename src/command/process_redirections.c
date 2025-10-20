/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_redirections.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:30:05 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:51:43 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#include "error.h"
#include "execution.h"
#include "helpers.h"
#include "redirections.h"
#include "types.h"
#include "main.h"
#include "constants.h"
#include "command.h"

static int	apply_input_redir(t_command *cmd, t_redir *r)
{
	int	fd;

	if (access(r->file, R_OK) < 0)
	{
		(void)error_errno_path((char *)"access", r->file);
		return (EX_GENERAL);
	}
	fd = open(r->file, O_RDONLY);
	if (fd < 0)
	{
		(void)error_errno_path((char *)"open", r->file);
		return (EX_GENERAL);
	}
	if (cmd->io_fds[0] != STDIN_FILENO)
		close(cmd->io_fds[0]);
	cmd->io_fds[0] = fd;
	return (EX_OK);
}

static int	apply_heredoc_redir(t_context *ctxt, t_command *cmd, t_redir *r)
{
	int	status;

	status = 0;
	if (cmd->io_fds[0] != STDIN_FILENO)
		return (0);
	status = setup_heredoc(ctxt, cmd, r->file, r->quoted);
	if (status)
	{
		if (status == EX_SIGINT)
			return (status);
		else
			status = EX_GENERAL;
	}
	return (status);
}

static int	apply_output_redir(t_command *cmd, t_redir *r)
{
	int	fd;

	fd = open_out(r->file, (r->type == APPEND));
	if (fd < 0)
		return (EX_GENERAL);
	if (cmd->io_fds[1] != STDOUT_FILENO)
		close(cmd->io_fds[1]);
	cmd->io_fds[1] = fd;
	return (EX_OK);
}

static int	apply_redir(t_context *ctxt, t_command *cmd, t_redir *r)
{
	if (r->type == IN)
		return (apply_input_redir(cmd, r));
	else if (r->type == HEREDOC)
		return (apply_heredoc_redir(ctxt, cmd, r));
	else if (r->type == OUT || r->type == APPEND)
		return (apply_output_redir(cmd, r));
	return (EX_OK);
}

int	process_redirections(t_context *ctxt, t_command *command)
{
	t_redir	*cur;
	int		status;

	cur = command->redirections;
	while (cur)
	{
		status = apply_redir(ctxt, command, cur);
		if (status)
			return (status);
		cur = cur->next;
	}
	return (EX_OK);
}
