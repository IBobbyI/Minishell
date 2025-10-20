/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dequote_concat.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 21:24:04 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "constants.h"
#include "helpers.h"
#include "types.h"
#include "parsing.h"

/*
 * Dequotes a single argv node in a command.
 */
static void	dequote_argv_node(t_strlist *argv)
{
	char	*dq;

	if (!argv || !argv->value)
		return ;
	dq = dequote_value(argv->value);
	if (dq)
	{
		free(argv->value);
		argv->value = dq;
	}
}

/*
 * Dequotes all argv in the commands array.
 */
void	dequote_and_concat(t_command *commands)
{
	size_t		i;
	t_strlist	*argv_cursor;

	if (!commands)
		return ;
	i = 0;
	while (commands[i].argc > 0)
	{
		argv_cursor = commands[i].argv;
		while (argv_cursor)
		{
			dequote_argv_node(argv_cursor);
			argv_cursor = argv_cursor->next;
		}
		i++;
	}
}
