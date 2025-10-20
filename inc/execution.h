/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 17:04:54 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 18:25:49 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include <stddef.h>

# include "types.h"

int			execute_commands(t_context *ctxt, t_command *commands,
				t_strlist *input);

void		free_child_and_argv(t_child_memory *memory, char **argv);
void		free_child_memory(t_child_memory *memory);
void		get_child_memory(t_child_memory *memory,
				t_context *ctxt, t_command *commands, t_strlist *input);

int			setup_heredoc(t_context *ctxt, t_command *command, char *delimiter,
				int quoted);
void		cleanup_heredoc(t_command *command);

char		*find_executable(char *command, t_context *ctxt);

char		*dup_without_quotes(char *s);

int			run_builtin(t_context *ctxt, t_command *commands, size_t ci,
				t_child_memory *child_memory);
t_builtin	*get_builtin(char *command);
void		remove_quotes(int ac, t_strlist *av);

/* Execution entry */
int			execute_command(t_context *ctxt, t_command *commands, size_t ci,
				t_child_memory *child_memory);

/* Handle single executions */
int			process_single_command(t_context *ctxt, t_command *commands,
				size_t i, t_child_memory *child_memory);

/* Exit execution */
void		exit_empty_command(t_child_memory *memory);
void		exit_not_found_cmd(t_command *cmd, t_child_memory *memory);
void		map_errno_and_exit(t_command *cmd, char **argv,
				t_child_memory *memory);
void		exit_if_empty(t_command *command, t_child_memory *memory);

/* Wait */
int			wait_for_commands(t_context *ctxt, t_command *commands);

/* Handle execution error */
void		handle_exec_error(t_command *command);
int			on_fork_error(t_command *commands, size_t ci);

/* Execution utils */
void		remove_quotes(int ac, t_strlist *av);
char		*dup_without_quotes(char *s);
void		remove_empty_args(t_command *command);

#endif /* EXECUTION_H */
