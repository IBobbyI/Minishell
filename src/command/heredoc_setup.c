/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_setup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 16:20:16 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:50:04 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include "constants.h"
#include "error.h"
#include "helpers.h"
#include "types.h"
#include "command.h"

/*
 * Generates a temporary filename for heredoc.
 */
static char	*generate_temp_filename(void)
{
	static int	counter = 0;
	char		*filename;
	char		*counter_str;

	counter_str = i_to_a(counter++);
	filename = str_cat("/tmp/heredoc_", counter_str);
	free(counter_str);
	return (filename);
}

/*
 * Initializes heredoc data structure.
 */
static void	init_heredoc_data(t_heredoc_data *data, t_context *ctxt,
		t_command *command, int fd)
{
	data->ctxt = ctxt;
	data->command = command;
	data->fd = fd;
}

/*
 * Initializes delimiter information.
 */
static void	init_delimiter_info(t_heredoc_data *data, char *delimiter,
		int quoted)
{
	data->delimiter = delimiter;
	data->delimiter_len = str_len(delimiter);
	data->quoted = quoted;
	data->sig_check = 0;
}

/*
 * Sets up heredoc for command.
 */
int	setup_heredoc(t_context *ctxt, t_command *command, char *delimiter,
		int quoted)
{
	char			*temp_filename;
	int				fd;
	int				w_error;
	t_heredoc_data	data;

	temp_filename = generate_temp_filename();
	if (!temp_filename)
		return (1);
	fd = open_temp_file(temp_filename);
	if (fd < 0)
	{
		free(temp_filename);
		return (EX_GENERAL);
	}
	init_heredoc_data(&data, ctxt, command, fd);
	init_delimiter_info(&data, delimiter, quoted);
	w_error = write_heredoc_content(&data);
	close(fd);
	if (w_error != 0)
		return (handle_write_error(w_error, temp_filename));
	w_error = setup_input_fd(command, temp_filename);
	unlink(temp_filename);
	free(temp_filename);
	return (w_error);
}

/*
 * Cleans up heredoc file descriptor.
 */
void	cleanup_heredoc(t_command *command)
{
	if (command->io_fds[0] > 2)
		close(command->io_fds[0]);
}
