/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_read.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 16:20:16 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:57:23 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <unistd.h>

#include "constants.h"
#include "helpers.h"
#include "main.h"
#include "types.h"

/*
 * Handles read errors in heredoc.
 */
static int	handle_read_error(t_command *command, t_read_state *state)
{
	if (state->n < 0)
	{
		if (errno == EINTR)
		{
			if (g_signal == SIGINT)
			{
				command->exit_status = EX_SIGINT;
				return (1);
			}
			return (2);
		}
		return (3);
	}
	if (state->ch == 0x04)
		return (3);
	return (0);
}

static int	handle_special_chars(t_read_state *state)
{
	char	abyss[2];

	if (state->ch == 0x7f && state->len)
	{
		state->len--;
		state->buffer[state->len] = '\0';
		return (1);
	}
	else if (state->ch == 0x1b)
	{
		read(STDIN_FILENO, &abyss, 2);
		abyss[0] = abyss[1];
		while (*abyss != '~' && !is_alpha(*abyss))
			read(STDIN_FILENO, &abyss, 1);
		return (1);
	}
	return (0);
}

/*
 * Processes the read loop for heredoc input.
 */
static int	process_read_loop(t_command *command, t_read_state *state)
{
	int		r_error;

	if (state->len >= BUFFER_SIZE - 1)
		return (1);
	state->n = read(STDIN_FILENO, &state->ch, 1);
	r_error = handle_read_error(command, state);
	if (r_error == 1)
		return (2);
	if (r_error == 2)
		return (3);
	if (r_error == 3)
		return (1);
	if (state->n == 0)
		return (1);
	if (handle_special_chars(state))
		return (0);
	write(STDOUT_FILENO, &state->ch, 1);
	if (state->ch == '\n')
	{
		state->buffer[state->len] = '\0';
		return (4);
	}
	state->buffer[state->len++] = state->ch;
	return (0);
}

/*
 * Reads a line for heredoc.
 */
char	*read_heredoc_line(t_command *command)
{
	t_read_state	state;
	int				loop_result;

	state.len = 0;
	while (1)
	{
		write(STDOUT_FILENO, "\033[2K\r> ", 7);
		write(STDOUT_FILENO, state.buffer, state.len);
		loop_result = process_read_loop(command, &state);
		if (loop_result == 1)
			break ;
		if (loop_result == 2)
			return (NULL);
		if (loop_result == 3)
			continue ;
		if (loop_result == 4)
			return (str_dup(state.buffer, state.len));
	}
	if (state.n == 0 && state.len > 0)
	{
		state.buffer[state.len] = '\0';
		return (str_dup(state.buffer, state.len));
	}
	return (NULL);
}
