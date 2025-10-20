/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 15:32:18 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:23:43 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include <stddef.h>
# include <signal.h>

# include "types.h"

extern volatile sig_atomic_t	g_signal;

void		command_init(t_command *command);
void		command_delete_array(t_command *commands);
t_command	*command_new_array(size_t size);

void		init_context(t_context *ctxt, int ac, char **av, char **envp );
void		destroy_context(t_context *ctxt);

int			configure_signals(t_context *ctxt);
void		reset_signals_for_child(void);

void		toggle_canonical_mode(void);
int			restore_terminal(t_context *ctxt);
int			configure_terminal(t_context *ctxt);

#endif /* MAIN_H */
