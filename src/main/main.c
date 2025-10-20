/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 16:40:18 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:02:58 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>

#include "input.h"
#include "main.h"
#include "types.h"
#include "helpers.h"
#include "error.h"
#include "constants.h"

volatile sig_atomic_t	g_signal;

/*
 * Main entry point of the shell.
 * Initializes the context with envp.
 * Configures signals.
 * Enters the input loop.
 * Destroys the context before exit.
 */
int	main(int ac, char **av, char **envp)
{
	t_context	ctxt;

	if (ac <= 2)
	{
		g_signal = 0;
		init_context(&ctxt, ac, av, envp);
		configure_signals(&ctxt);
		configure_terminal(&ctxt);
		input_loop(&ctxt);
		restore_terminal(&ctxt);
		destroy_context(&ctxt);
	}
	else
	{
		error_msg("usage", "./minishell [c/C] (OPTIONAL: for custom prompt)\n");
		return (EX_OK);
	}
	return (EX_OK);
}
