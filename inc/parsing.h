/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 01:12:57 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "types.h"

t_strlist		*lexer(char *input);

/* Lexer states */
void			handle_normal_state(t_lexer_state *state, char *input);
void			handle_single_quote_state(t_lexer_state *state, char *input);
void			handle_double_quote_state(t_lexer_state *state, char *input);

/* Lexer handlers */
void			handle_operator(t_lexer_state *state, char *input);
void			handle_space_in_normal(t_lexer_state *state);
void			handle_quote_in_normal(t_lexer_state *state, char *input);

/* Lexer utils */
t_lexer_state	*init_lexer_state(void);
int				is_operator_start(char c);
void			append_char_to_token(char **token, char c);
t_strlist		*create_token(t_strlist **head, char *value, t_operator type);
void			create_operator_token(t_lexer_state *state, char *op, int len,
					t_operator type);

/* Expansion */
void			perform_expansions(t_context *ctxt, t_strlist *tokens);
void			process_expansion_loop(t_context *ctxt, t_strlist *node,
					t_expansion_state *state);
int				expand_special(t_context *ctxt, char **value, size_t *start);
int				expand_variable(t_context *ctxt, char **value, size_t *start);

t_strlist		*split_expanded_token(char *value);

/* Dequote and Concatenation */
void			dequote_and_concat(t_command *commands);
char			*dequote_value(const char *s);

/* Parsing */
t_command		*parse_commands(t_strlist **input);
int				set_io(t_strlist **input, t_command *commands, size_t *ci,
					t_operator operator);
size_t			count_pipes(t_strlist *input);
int				on_syntax_error(t_command *commands, size_t ci, char *location);

/* Path handling*/
char			*find_executable(char *command, t_context *ctxt);
void			resolve_paths(t_context *ctxt, t_command *commands);

#endif /* PARSING_H */
