/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   resolve_paths.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:42:28 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 17:45:57 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

#include "parsing.h"
#include "types.h"
#include "constants.h"

/*
 * Resolves executable paths for each command.
 */
void	resolve_paths(t_context *ctxt, t_command *commands)
{
	size_t	i;
	char	*path;

	i = 0;
	while (commands[i].argc > 0)
	{
		path = find_executable(commands[i].argv->value, ctxt);
		if (!path)
		{
			commands[i].path = NULL;
			commands[i].exit_status = EX_NOT_FOUND;
		}
		else
			commands[i].path = path;
		i++;
	}
}
