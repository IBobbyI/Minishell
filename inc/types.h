/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 16:42:58 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/23 13:38:01 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <termios.h>
# include <sys/types.h> /* for pid_t */

# include "constants.h"

typedef struct s_context		t_context;
typedef struct s_command		t_command;
typedef struct s_child_memory	t_child_memory;

typedef struct termios			t_termconf;
typedef pid_t					t_pid;
typedef int						(t_builtin)(t_context *, t_command *,
	t_child_memory *child_memory);

/* Heredoc data structures */
typedef struct s_read_state
{
	char				buffer[BUFFER_SIZE];
	size_t				len;
	char				ch;
	ssize_t				n;
}						t_read_state;

typedef struct s_heredoc_data
{
	t_context			*ctxt;
	t_command			*command;
	int					fd;
	char				*delimiter;
	size_t				delimiter_len;
	int					quoted;
	int					sig_check;
}						t_heredoc_data;

/* Expansion data structures */
typedef struct s_split_state
{
	struct s_strlist	*token_list;
	char				*current_token;
	size_t				i;
	int					in_single;
	int					in_double;
}						t_split_state;

typedef struct s_expansion_state
{
	size_t				i;
	int					in_single;
	int					in_double;
}						t_expansion_state;

/* Dequoting data structures */
typedef struct s_dequote_state
{
	size_t				i;
	size_t				o;
	int					in_sq;
	int					in_dq;
}						t_dequote_state;

/* Token types */
typedef enum e_operator
{
	WORD,
	PIPE,
	IN,
	HEREDOC,
	OUT,
	APPEND,
	END
}						t_operator;

/* Redirection structures */
typedef struct s_redir
{
	t_operator			type;
	char				*file;
	int					quoted;
	struct s_redir		*next;
}						t_redir;

/* Lexer struct */
typedef struct s_lexer_state
{
	struct s_strlist	*token_list;
	char				*current_token;
	t_operator			token_type;
	size_t				i;
	int					state;
}	t_lexer_state;

/* Input structure (Chained list) */
typedef struct s_strlist
{
	char				*value;
	t_operator			type;
	struct s_strlist	*next;
}						t_strlist;

/* Command data structure */
typedef struct s_command
{
	int					argc;
	t_strlist			*argv;
	char				*path;
	int					io_fds[2];
	t_redir				*redirections;
	int					pipe_ends_to_close[2];
	t_pid				pid;
	int					exit_status;
}						t_command;

/* Prompt data structure */
typedef struct s_prompt
{
	char				*user;
	char				*hostname;
	char				*cwd;
	char				*exit_str;
	char				*exit_color;
}						t_prompt;

/* Global program data strcture */
typedef struct s_context
{
	char				*my_pid;
	char				**envp;
	t_strlist			*env;
	int					envp_needs_update;
	t_termconf			termconf_original;
	t_termconf			termconf;
	int					last_exit_status;
	int					custom;
}						t_context;

/* Data structure for child memory */
typedef struct s_child_memory
{
	t_context			*context;
	t_command			*commands;
	t_strlist			*input;
}						t_child_memory;

#endif /* TYPES_H */
