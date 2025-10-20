/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 11:11:42 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:25:50 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>

#include "execution.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "redirections.h"

/*
 * Deletes an array of commands, freeing all allocated memory.
 * Iterates through the array until argc < 0.
 * Frees io_filenames, output_files, heredoc_delimiter, path, argv.
 */
void	command_delete_array(t_command *commands)
{
	size_t	i;

	i = 0;
	while (commands[i].argc >= 0)
	{
		if (commands[i].path)
			free(commands[i].path);
		if (commands[i].argv)
			strlist_delete_all(&commands[i].argv);
		if (commands[i].redirections)
			redir_delete_all(&commands[i].redirections);
		i++;
	}
	free(commands);
}

/*
 * Allocates a new array of commands of the given size.
 * Initializes each command with command_init.
 * The last element has argc = -1 and argv = NULL.
 */
t_command	*command_new_array(size_t size)
{
	t_command	*commands;
	size_t		i;

	commands = malloc((size + 1) * sizeof(t_command));
	if (!commands)
		return (NULL);
	i = 0;
	while (i < size)
	{
		command_init(commands + i);
		i++;
	}
	commands[i].argc = -1;
	commands[i].argv = NULL;
	return (commands);
}
