/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 17:55:37 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INPUT_H
# define INPUT_H

# include <stdbool.h>

# include "types.h"

void		input_loop(t_context *ctxt);
int			readinput(t_strlist **input, t_context *ctxt);
char		*build_prompt(t_context *ctxt);
bool		is_input_empty(t_strlist *input);
void		cleanup_input(t_strlist **input);
void		cleanup_tokens(t_strlist **tokens);
t_strlist	*get_tokens(t_strlist *input);
void		process_tokens(t_context *ctxt, t_strlist *tokens);
t_command	*parse_and_process_commands(t_strlist **tokens);
void		execute_if_commands(t_context *ctxt, t_command *commands,
				t_strlist *input);

#endif /* INPUT_H */
