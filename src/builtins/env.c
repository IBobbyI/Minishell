/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 14:20:24 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 13:27:41 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "helpers.h"
#include "types.h"
#include "constants.h"

/* TODO :
 * - When changing env variables, they end up at
 * the end of the array, see if it is needed to have them
 * stay at their place if they already exist before change
*/

/*
 * Prints environment variables.
 */
int	builtin_env(t_context *ctxt, t_command *command,
	t_child_memory *child_memory)
{
	t_strlist	*cursor;

	(void)command;
	(void)child_memory;
	cursor = ctxt->env;
	while (cursor)
	{
		if (str_char(cursor->value, '='))
		{
			write(1, cursor->value, str_len(cursor->value));
			write(1, "\n", 1);
		}
		cursor = cursor->next;
	}
	return (EX_OK);
}
