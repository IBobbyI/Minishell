/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   readinput.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 15:18:19 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <stdlib.h>
#include <unistd.h>

#include "constants.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "input.h"

static int	has_unmached_quotes(char *line)
{
	char	quote;
	int		count;

	quote = '\0';
	count = 0;
	while (*line)
	{
		if ((!quote && is_quote(*line)) || (quote && *line == quote))
		{
			count++;
			if (count % 2)
				quote = *line;
			else
				quote = '\0';
		}
		line++;
	}
	return (count % 2);
}

static int	exit_read(char *prompt)
{
	rl_clear_history();
	write(1, "exit\n", 5);
	free(prompt);
	return (EX_GENERAL);
}

static void	handle_unmatched_quotes(char *line)
{
	if (*line)
		write(2, "Error: unmached quotes!\n", 24);
	free(line);
}

/*
 * Reads input from the user using readline.
 * Handles history and checks for unmatched quotes.
 */
int	readinput(t_strlist **input, t_context *ctxt)
{
	char	*line;
	char	*prompt;

	prompt = build_prompt(ctxt);
	line = readline(prompt);
	if (g_signal == SIGINT)
	{
		ctxt->last_exit_status = EX_SIGINT;
		g_signal = 0;
	}
	if (!line)
		return (exit_read(prompt));
	if (*line)
		add_history(line);
	if (has_unmached_quotes(line) || !*line)
	{
		handle_unmatched_quotes(line);
		free(prompt);
		*input = NULL;
		return (EX_OK);
	}
	*input = strlist_new(str_dup(line, -1));
	free(line);
	free(prompt);
	return (EX_OK);
}
