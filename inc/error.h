/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:43:13 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_H
# define ERROR_H

/* Core emitters (print to STDERR, return an exit code) */
int		error_msg(char *subject, char *detail);
int		error_errno(char *subject, char *detail);
int		error_with_arg(char *subject, char *arg, char *message);
int		error_syscall(char *syscall_name);

/* Domain-specific helpers (preferred in call sites) */
int		error_cmd_not_found(char *cmd);
int		error_permission_denied(char *path);
int		error_is_directory(char *path);
int		error_no_such_file_or_dir(char *path);
int		error_invalid_identifier(char *builtin, char *ident);
int		error_syntax(char *token);

/* Tiny helpers you may find handy */
int		error_errno_path(char *op, char *path); /* op like "open", "dup2" */

/* Internal helpers */
void	write_all(int fd, char *s);
void	write_byte(int fd, char c);
void	prefix(void);
void	print_subject_detail(char *subject, char *detail,
			int colon_after_subject);

#endif /* ERROR_H */
