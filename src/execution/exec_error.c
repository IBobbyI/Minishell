/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_error.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:06:44 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 18:28:40 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <sys/stat.h>

#include "execution.h"
#include "error.h"
#include "command.h"

/*
 * Handles fork error.
 */
int	on_fork_error(t_command *commands, size_t ci)
{
	(void)error_syscall((char *)"fork");
	close_command_io(commands + ci, 1, 1);
	return (EX_GENERAL);
}

/*
 * Handles execution error and prints message.
 */
void	handle_exec_error(t_command *command)
{
	struct stat	st;

	if (command->path && stat(command->path, &st) == 0 && S_ISDIR(st.st_mode))
		(void)error_is_directory(command->path);
	else if (errno == EACCES)
		(void)error_permission_denied(command->path);
	else if (errno == EISDIR)
		(void)error_no_such_file_or_dir(command->path);
	else if (errno == ENOENT)
		(void)error_no_such_file_or_dir(command->path);
	else if (errno == ENOEXEC)
		(void)error_errno((char *)"execve format error", command->path);
	else
		(void)error_errno((char *)"execve", command->path);
}
