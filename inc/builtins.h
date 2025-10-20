/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 14:16:47 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:23:34 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "types.h"

int			builtin_cd(t_context *ctxt, t_command *command,
				t_child_memory *child_memory);
int			builtin_echo(t_context *ctxt, t_command *command,
				t_child_memory *child_memory);
int			builtin_export(t_context *ctxt, t_command *command,
				t_child_memory *child_memory);
/* Export utils */
void		print_invalid_identifier(char *arg);
void		write_escaped_value(char *s);
int			str_cmp(const char *a, const char *b);
void		sort_strarray(char **arr);
int			builtin_env(t_context *ctxt, t_command *command,
				t_child_memory *child_memory);
int			builtin_pwd(t_context *ctxt, t_command *command,
				t_child_memory *child_memory);
int			builtin_unset(t_context *ctxt, t_command *command,
				t_child_memory *child_memory);
int			builtin_exit(t_context *ctxt, t_command *cmd,
				t_child_memory *child_memory);
/* Exit utils*/
int			is_numeric(const char *s);
char		*unquote_all(const char *s);

/* Shared identifier validators for export/unset */
int			valid_assign_syntax(char *s);
int			valid_unset_name(char *s);
int			ident_parse_name_len(const char *s, size_t *name_len);

#endif /* BUILTINS_H */
