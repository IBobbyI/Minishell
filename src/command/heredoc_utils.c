/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 16:20:16 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:51:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#include "constants.h"
#include "error.h"
#include "helpers.h"
#include "parsing.h"
#include "types.h"

/*
 * Expands variables in a heredoc line without splitting.
 */
void	expand_line_for_heredoc(t_context *ctxt, char **line)
{
	t_expansion_state	state;

	state.i = 0;
	state.in_single = 0;
	state.in_double = 0;
	while ((*line)[state.i])
	{
		if ((*line)[state.i] == '\'' && !state.in_double)
			state.in_single = !state.in_single;
		else if ((*line)[state.i] == '\"' && !state.in_single)
			state.in_double = !state.in_double;
		else if ((*line)[state.i] == '$' && !state.in_single)
		{
			if (!expand_special(ctxt, line, &state.i))
				continue ;
			if (!expand_variable(ctxt, line, &state.i))
				continue ;
		}
		state.i++;
	}
}

/*
 * Checks if the line matches the delimiter.
 */
int	check_delimiter(char *line, char *delimiter, size_t delimiter_len)
{
	if (str_len(line) == delimiter_len && str_match_until(line,
			delimiter) == delimiter_len)
		return (1);
	return (0);
}

/*
 * Opens the temporary file for heredoc.
 */
int	open_temp_file(char *temp_filename)
{
	int	fd;

	fd = open(temp_filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd < 0)
	{
		(void)error_errno_path((char *)"open", temp_filename);
		return (-1);
	}
	return (fd);
}

/*
 * Sets up the input file descriptor for the command.
 */
int	setup_input_fd(t_command *command, char *temp_filename)
{
	if (command->io_fds[0] != STDIN_FILENO)
		close(command->io_fds[0]);
	command->io_fds[0] = open(temp_filename, 0, 0644);
	if (command->io_fds[0] < 0)
		return (EX_GENERAL);
	return (EX_OK);
}

/*
 * Handles write errors and cleans up.
 */
int	handle_write_error(int w_error, char *temp_filename)
{
	unlink(temp_filename);
	free(temp_filename);
	if (w_error == EX_SIGINT)
		return (EX_SIGINT);
	return (EX_GENERAL);
}
