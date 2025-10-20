/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 04:16:27 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 13:59:48 by boschwie         ###   ########.fr       */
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
#include "command.h"

/*
 * Handles syntax errors by reporting and cleaning up.
 */
int	on_syntax_error(t_command *commands, size_t ci, char *location)
{
	(void)error_syntax(location);
	if (ci != (size_t)-1 && commands && commands[ci].argc > 0)
		close_command_io(commands + ci, 1, 1);
	return (EX_GENERAL);
}

/*
 * Counts the number of pipe operators in the input.
 */
size_t	count_pipes(t_strlist *input)
{
	size_t	pipe_count;

	pipe_count = 0;
	while (input)
	{
		if (input->type == PIPE)
			pipe_count++;
		input = input->next;
	}
	return (pipe_count);
}

/*
 * Handles pipe operator, advancing command index.
 */
static int	handle_pipe_operator(t_strlist **input, t_command *commands,
		size_t *ci)
{
	t_operator	next;

	if ((*input)->next)
		next = (*input)->next->type;
	else
		next = END;
	if (next == PIPE || next == END)
		return (on_syntax_error(commands, *ci, (*input)->value));
	strlist_delete(input);
	(*ci)++;
	return (EX_OK);
}

static int	expect_word_after(t_strlist **input, t_command *commands,
		size_t *ci, t_operator op)
{
	t_operator	next;
	char		*raw_filename;
	char		*dq_filename;
	int			was_quoted;

	raw_filename = NULL;
	if ((*input)->next)
		next = (*input)->next->type;
	else
		next = END;
	if (next != WORD)
		return (on_syntax_error(commands, *ci, (*input)->value));
	strlist_delete(input);
	raw_filename = strlist_remove(input);
	dq_filename = dequote_value(raw_filename);
	was_quoted = has_quotes(raw_filename);
	if (dq_filename != raw_filename)
		free(raw_filename);
	add_redirection(commands + *ci, op, dq_filename, was_quoted);
	return (EX_OK);
}

/*
 * Dispatches to the appropriate handler based on operator.
 */
int	set_io(t_strlist **input, t_command *commands, size_t *ci,
		t_operator operator)
{
	if (operator == PIPE)
		return (handle_pipe_operator(input, commands, ci));
	else if (operator == IN)
		return (expect_word_after(input, commands, ci, IN));
	else if (operator == HEREDOC)
		return (expect_word_after(input, commands, ci, HEREDOC));
	else if (operator == OUT)
		return (expect_word_after(input, commands, ci, OUT));
	else if (operator == APPEND)
		return (expect_word_after(input, commands, ci, APPEND));
	return (EX_OK);
}
