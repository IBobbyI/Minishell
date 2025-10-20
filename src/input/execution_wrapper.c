/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_wrapper.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 17:26:23 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <signal.h>
#include <stdbool.h>

#include "constants.h"
#include "execution.h"
#include "helpers.h"
#include "input.h"
#include "main.h"
#include "parsing.h"
#include "types.h"

/*
 * Executes commands if they exist, then cleans up.
 */
void	execute_if_commands(t_context *ctxt, t_command *commands,
		t_strlist *input)
{
	if (commands)
	{
		resolve_paths(ctxt, commands);
		execute_commands(ctxt, commands, input);
		command_delete_array(commands);
	}
}
