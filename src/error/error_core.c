/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_core.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:42:51 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:09:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <string.h>
#include <unistd.h>

#include "error.h"
#include "helpers.h"
#include "constants.h"

/* minishell: subject: detail */
int	error_msg(char *subject, char *detail)
{
	prefix();
	if (subject && *subject)
	{
		write_all(STDERR_FILENO, subject);
		write_all(STDERR_FILENO, ": ");
	}
	if (detail && *detail)
		write_all(STDERR_FILENO, detail);
	write_byte(STDERR_FILENO, '\n');
	return (EX_GENERAL);
}

/* minishell: subject: detail: strerror(errno) */
int	error_errno(char *subject, char *detail)
{
	int	saved;

	saved = errno;
	prefix();
	if (subject && *subject)
	{
		write_all(STDERR_FILENO, subject);
		if (detail && *detail)
			write_all(STDERR_FILENO, ": ");
	}
	if (detail && *detail)
	{
		write_all(STDERR_FILENO, detail);
		write_all(STDERR_FILENO, ": ");
	}
	write_all(STDERR_FILENO, strerror(saved));
	write_byte(STDERR_FILENO, '\n');
	return (EX_GENERAL);
}
