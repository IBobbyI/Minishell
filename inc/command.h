/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:48:23 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 13:58:00 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMAND_H
# define COMMAND_H

# include "types.h"

/* Heredoc */
int			setup_heredoc(t_context *ctxt, t_command *command, char *delimiter,
				int quoted);
void		cleanup_heredoc(t_command *command);

int			open_temp_file(char *temp_filename);
int			write_heredoc_content(t_heredoc_data *data);
int			handle_write_error(int w_error, char *temp_filename);
int			setup_input_fd(t_command *command, char *temp_filename);
char		*read_heredoc_line(t_command *command);
void		expand_line_for_heredoc(t_context *ctxt, char **line);
int			check_delimiter(char *line, char *delimiter, size_t delimiter_len);

/* Command */
int			close_command_io(t_command *command, int close_in, int close_out);
int			setup_command_io(t_context *ctxt, t_command *command);
int			apply_command_io(t_command *command);
int			pipe_commands(t_command *commands, size_t command_index);
void		cleanup_command_pipes(t_command *commands, size_t i);

#endif /* COMMAND_H*/
