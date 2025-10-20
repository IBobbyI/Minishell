/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handling.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 15:16:23 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:42:57 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

#include "types.h"
#include "main.h"
#include "constants.h"

/* A perfectly sane person would think that we HAVE to use a global variable...
 * But I'm not like that... I know I'm better. I will make something great...
 * I WILL MAKE SOMETHING THAT A MERE MORTAL WHOULD NEVER BE ABLE TO CREATE!
 */

/*
 * Handles SIGINT signal.
 * Replaces the current line with empty string.
 * Sets rl_done to 1 and prints a newline.
 */
static void	handle_signal(int signal)
{
	if (signal == SIGINT)
		g_signal = SIGINT;
}

/*
 * Resets signals to default for child processes.
 * Sets SIGINT and SIGQUIT to SIG_DFL. */
void	reset_signals_for_child(void)
{
	struct sigaction	sa;

	sa.sa_handler = SIG_DFL;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}

/*
 * Configures signal handlers.
 * Sets SIGINT to handle_signal.
 * Ignores SIGQUIT.
 */
int	configure_signals(t_context *ctxt)
{
	struct sigaction	sa;

	(void)ctxt;
	sa.sa_handler = handle_signal;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGINT, &sa, NULL) < 0)
	{
		perror("failed to set SIGINT handler");
		return (EX_GENERAL);
	}
	if (signal(SIGQUIT, SIG_IGN) == SIG_ERR)
	{
		perror("failed to set SIGQUIT as ignored");
		return (EX_GENERAL);
	}
	return (EX_OK);
}
