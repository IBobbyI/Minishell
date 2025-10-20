/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_helpers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:42:51 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:10:16 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "error.h"
#include "helpers.h"

void	write_all(int fd, char *s)
{
	size_t	left;
	size_t	w;

	if (!s)
		return ;
	left = str_len(s);
	while (left > 0)
	{
		w = write(fd, s, left);
		if (w <= 0)
			return ;
		s += w;
		left -= (size_t)w;
	}
}

void	write_byte(int fd, char c)
{
	(void)write(fd, &c, 1);
}

void	prefix(void)
{
	write_all(STDERR_FILENO, "minishell: ");
}

void	print_subject_detail(char *subject, char *detail,
		int colon_after_subject)
{
	prefix();
	if (subject && *subject)
	{
		write_all(STDERR_FILENO, subject);
		if (colon_after_subject)
		{
			write_all(STDERR_FILENO, ": ");
		}
		else if (detail && *detail)
		{
			write_byte(STDERR_FILENO, ' ');
		}
	}
	if (detail && *detail)
		write_all(STDERR_FILENO, detail);
	write_byte(STDERR_FILENO, '\n');
}
