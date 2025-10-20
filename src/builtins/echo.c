/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 14:01:12 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 13:27:45 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "helpers.h"
#include "constants.h"

/*
 * Checks if string is -n option for echo.
 */
static int	is_echo_n_option(const char *s)
{
	size_t	i;

	if (!s || s[0] != '-')
		return (0);
	i = 1;
	if (!s[i])
		return (0);
	while (s[i] == 'n')
		i++;
	return (s[i] == '\0' && i > 1);
}

/*
 * Consumes -n flags and sets print_newline.
 */
static void	consume_n_flags(t_strlist **av, int *print_newline)
{
	while (*av && is_echo_n_option((*av)->value))
	{
		*print_newline = 0;
		*av = (*av)->next;
	}
}

/*
 * Writes arguments with spaces between them.
 */
static int	write_with_spaces(t_strlist *av)
{
	int	first;

	first = 1;
	while (av)
	{
		if (!first)
		{
			if (write(1, " ", 1) < 0)
				return (1);
		}
		if (write(1, av->value, str_len(av->value)) < 0)
			return (1);
		first = 0;
		av = av->next;
	}
	return (EX_OK);
}

/*
 * Prints arguments to stdout.
 */
int	builtin_echo(t_context *ctxt, t_command *command,
	t_child_memory *child_memory)
{
	int			print_newline;
	t_strlist	*av;

	(void)ctxt;
	(void)child_memory;
	print_newline = 1;
	av = command->argv->next;
	consume_n_flags(&av, &print_newline);
	if (write_with_spaces(av))
		return (EX_GENERAL);
	if (print_newline)
		return (write(1, "\n", 1) < 0);
	return (EX_OK);
}
