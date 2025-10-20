/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_write.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 16:20:16 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:54:22 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>

#include "constants.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "command.h"

/*
 * Handles SIGINT during write.
 */
static int	handle_sigint_in_write(t_command *command)
{
	if (g_signal == SIGINT)
	{
		write(1, "\n", 1);
		g_signal = 0;
		command->exit_status = EX_SIGINT;
		return (EX_SIGINT);
	}
	return (0);
}

/*
 * Writes a line to the file descriptor.
 */
static int	write_line_to_fd(t_heredoc_data *data, char *line)
{
	write(data->fd, line, str_len(line));
	write(data->fd, "\n", 1);
	return (0);
}

/*
 * Processes a line in heredoc.
 */
static int	process_line_in_heredoc(t_heredoc_data *data, char *line)
{
	data->sig_check = handle_sigint_in_write(data->command);
	if (data->sig_check != 0)
	{
		free(line);
		return (1);
	}
	if (!line)
	{
		write(STDERR_FILENO,
			"warning: here-document delimited by end-of-file\n", 48);
		return (2);
	}
	if (check_delimiter(line, data->delimiter, data->delimiter_len))
	{
		free(line);
		return (2);
	}
	if (!data->quoted)
		expand_line_for_heredoc(data->ctxt, &line);
	write_line_to_fd(data, line);
	free(line);
	return (0);
}

/*
 * Writes the heredoc content.
 */
int	write_heredoc_content(t_heredoc_data *data)
{
	char	*line;
	int		process_result;

	toggle_canonical_mode();
	while (1)
	{
		write(STDOUT_FILENO, HEREDOC_PROMPT, str_len(HEREDOC_PROMPT));
		line = read_heredoc_line(data->command);
		process_result = process_line_in_heredoc(data, line);
		if (process_result == 1)
		{
			toggle_canonical_mode();
			return (data->sig_check);
		}
		if (process_result == 2)
			break ;
	}
	toggle_canonical_mode();
	return (EX_OK);
}
