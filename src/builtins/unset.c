/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 16:50:04 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:40:17 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdio.h>
#include <unistd.h>

#include "builtins.h"
#include "environment.h"
#include "error.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "constants.h"

/*
 * Unsets environment variables.
 */
int	builtin_unset(t_context *ctxt, t_command *command,
	t_child_memory *child_memory)
{
	t_strlist	*cursor;
	int			status;

	(void)child_memory;
	if (command->argc < 2)
		return (EX_OK);
	status = 0;
	cursor = command->argv->next;
	while (cursor)
	{
		if (!valid_unset_name(cursor->value))
			status = error_invalid_identifier((char *)"unset", cursor->value);
		else
			unset_env(ctxt, cursor->value);
		cursor = cursor->next;
	}
	return (status);
}
