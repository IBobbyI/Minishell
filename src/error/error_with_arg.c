/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_with_arg.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:42:51 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:10:34 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "constants.h"
#include "error.h"

/* minishell: subject: arg: message */
int	error_with_arg(char *subject, char *arg, char *message)
{
	prefix();
	if (subject && *subject)
	{
		write_all(STDERR_FILENO, subject);
		write_all(STDERR_FILENO, ": ");
	}
	if (arg && *arg)
	{
		write_all(STDERR_FILENO, arg);
		write_all(STDERR_FILENO, ": ");
	}
	if (message && *message)
		write_all(STDERR_FILENO, message);
	write_byte(STDERR_FILENO, '\n');
	return (EX_GENERAL);
}

/* Equivalent to perror but with minishell prefix */
int	error_syscall(char *syscall_name)
{
	return (error_errno(syscall_name, NULL));
}

/* Convenience: minishell: op: path: strerror(errno) */
int	error_errno_path(char *op, char *path)
{
	return (error_errno(op, path));
}
