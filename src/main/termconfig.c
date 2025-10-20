/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   termconfig.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 17:49:56 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 16:42:09 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>

#include "error.h"
#include "types.h"
#include "constants.h"

/*
 * Toggle canonical mode.
 * In non-canonical mode, arrow keys won't move the cursor.
 */
void	toggle_canonical_mode(void)
{
	static t_termconf	original;
	static int			flip = 0;
	t_termconf			noncanonical;

	if (!flip)
	{
		tcgetattr(STDIN_FILENO, &original);
		tcgetattr(STDIN_FILENO, &noncanonical);
		noncanonical.c_lflag &= ~(ICANON | ECHO);
		noncanonical.c_cc[VMIN] = 1;
		noncanonical.c_cc[VTIME] = 0;
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &noncanonical);
		flip = 1;
	}
	else
	{
		tcsetattr(STDIN_FILENO, TCSANOW, &original);
		flip = 0;
	}
}

/*
 * Restores the original terminal configuration.
 * Uses tcsetattr to set the original termconf.
 */
int	restore_terminal(t_context *ctxt)
{
	if (!isatty(STDIN_FILENO))
		return (EX_OK);
	if (tcsetattr(STDIN_FILENO, TCSANOW, &ctxt->termconf_original))
	{
		(void)error_syscall((char *)"tcsetattr");
		return (EX_GENERAL);
	}
	return (EX_OK);
}

/*
 * Configures the terminal for the shell.
 * Saves the original configuration.
 * Modifies to turn off ECHOCTL.
 * Applies the new configuration.
 */
int	configure_terminal(t_context *ctxt)
{
	if (!isatty(STDIN_FILENO))
		return (EX_OK);
	if (tcgetattr(STDIN_FILENO, &ctxt->termconf_original))
	{
		(void)error_syscall((char *)"tcsetattr");
		return (EX_GENERAL);
	}
	ctxt->termconf = ctxt->termconf_original;
	ctxt->termconf.c_lflag &= ~ECHOCTL;
	if (tcsetattr(STDIN_FILENO, TCSANOW, &ctxt->termconf))
	{
		(void)error_syscall((char *)"tcsetattr");
		return (EX_GENERAL);
	}
	return (EX_OK);
}
