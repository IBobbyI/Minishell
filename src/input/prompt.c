/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 15:18:19 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/history.h>
#include <readline/readline.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#include "constants.h"
#include "helpers.h"
#include "types.h"
#include "main.h"

/* Helper to get hostname (from env or /proc)
 * if getenv doesn't work
 */
static char	*get_hostname(void)
{
	static char	buffer[256];
	char		*hostname;
	int			fd;
	size_t		bytes;
	int			i;

	i = -1;
	hostname = getenv("HOSTNAME");
	if (hostname)
		return (hostname);
	fd = open("/proc/sys/kernel/hostname", O_RDONLY);
	if (fd == -1)
		return ("unknown");
	bytes = read(fd, buffer, sizeof(buffer) - 1);
	close(fd);
	if (bytes <= 0)
		return ("unknown");
	buffer[bytes] = '\0';
	while (buffer[++i])
	{
		if (buffer[i] == '\n')
			buffer[i] = '\0';
	}
	return (buffer);
}

void	init_prompt_data(t_prompt *data, t_context *ctxt)
{
	data->user = getenv("USER");
	data->hostname = get_hostname();
	data->cwd = getcwd(NULL, 0);
	data->exit_str = i_to_a(ctxt->last_exit_status);
	if (ctxt->last_exit_status == 0)
		data->exit_color = "\033[32m";
	else
		data->exit_color = "\033[31m";
	if (!data->user)
		data->user = "unknown";
	if (!data->cwd)
		data->cwd = "~";
}

static char	*append_and_free(char *base, char *append)
{
	char	*new_str;

	new_str = str_cat(base, append);
	free(base);
	return (new_str);
}

char	*concatenate_prompt(t_prompt *data)
{
	char	*prompt;

	prompt = append_and_free(str_cat("\033[1m\033[34m", data->user),
			"\033[35m@");
	prompt = append_and_free(prompt, data->hostname);
	prompt = append_and_free(prompt, "\033[1m\033[36m:");
	prompt = append_and_free(prompt, data->cwd);
	prompt = append_and_free(prompt, " ");
	prompt = append_and_free(prompt, data->exit_color);
	prompt = append_and_free(prompt, "(");
	prompt = append_and_free(prompt, data->exit_str);
	prompt = append_and_free(prompt, ")\033[0m\n$> ");
	return (prompt);
}

char	*build_prompt(t_context *ctxt)
{
	t_prompt	data;
	char		*prompt;

	init_prompt_data(&data, ctxt);
	if (isatty(STDIN_FILENO) && ctxt->custom)
		prompt = concatenate_prompt(&data);
	else
		prompt = str_dup(PROMPT, -1);
	if (data.cwd[0] != '~')
		free(data.cwd);
	free(data.exit_str);
	return (prompt);
}
