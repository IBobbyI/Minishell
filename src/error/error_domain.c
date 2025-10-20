/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_domain.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:42:51 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:09:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "error.h"
#include "constants.h"

/* minishell: cmd: command not found */
int	error_cmd_not_found(char *cmd)
{
	prefix();
	if (cmd && *cmd)
	{
		write_all(STDERR_FILENO, cmd);
		write_all(STDERR_FILENO, ": ");
	}
	write_all(STDERR_FILENO, "command not found");
	write_byte(STDERR_FILENO, '\n');
	return (EX_NOT_FOUND);
}

/* minishell: path: Permission denied */
int	error_permission_denied(char *path)
{
	print_subject_detail(path, "Permission denied", 1);
	return (EX_CANNOT_EXEC);
}

/* minishell: path: is a directory */
int	error_is_directory(char *path)
{
	print_subject_detail(path, "Is a directory", 1);
	return (EX_CANNOT_EXEC);
}

/* minishell: path: No such file or directory */
int	error_no_such_file_or_dir(char *path)
{
	print_subject_detail(path, "No such file or directory", 1);
	return (EX_GENERAL);
}
