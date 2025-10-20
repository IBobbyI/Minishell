/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 04:16:27 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 11:59:59 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>

#include "constants.h"
#include "error.h"
#include "execution.h"
#include "helpers.h"
#include "main.h"
#include "parsing.h"
#include "redirections.h"
#include "types.h"

static int	parse_loop(t_strlist **input, t_command *commands)
{
	t_operator	operator;
	size_t		ci;
	t_strlist	*node;

	ci = 0;
	while ((*input))
	{
		operator = (*input)->type;
		if (operator == WORD)
		{
			node = *input;
			*input = (*input)->next;
			node->next = NULL;
			if (!commands[ci].argc)
				commands[ci].argv = node;
			else
				strlist_add_back(&commands[ci].argv, node);
			commands[ci].argc++;
		}
		else if (set_io(input, commands, &ci, operator))
			return (EX_GENERAL);
	}
	return (EX_OK);
}

/*
 * Parses the input tokens into an array of commands.
 */
t_command	*parse_commands(t_strlist **input)
{
	t_command	*commands;

	if ((*input) && (*input)->type == PIPE && on_syntax_error(NULL, -1,
			(*input)->value))
		return (NULL);
	commands = command_new_array(count_pipes((*input)) + 1);
	if (!commands)
		return (NULL);
	if (parse_loop(input, commands))
	{
		command_delete_array(commands);
		return (NULL);
	}
	return (commands);
}
