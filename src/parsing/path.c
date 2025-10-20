/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 16:01:27 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 17:41:02 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>

#include "execution.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "environment.h"

/*
 * Builds a full executable path by concatenating dir and command.
 */
char	*build_executable_path(char *dir, char *command)
{
	char	*dir_with_slash;
	char	*full_path;

	dir_with_slash = str_cat(dir, "/");
	full_path = str_cat(dir_with_slash, command);
	free(dir_with_slash);
	return (full_path);
}

/*
 * Searches for the command in PATH directories.
 */
/* Looks for the PATH= variable in the environment and, if found,
 * attempts to build an executable path to the command given as parameter */
char	*search_in_path(char *command, t_context *ctxt)
{
	char	*path_env;
	char	**dirs;
	char	*full_path;
	int		i;

	path_env = get_env(ctxt, "PATH");
	if (!path_env)
		return (NULL);
	dirs = split(path_env, ':');
	if (!dirs)
		return (NULL);
	i = -1;
	while (dirs[++i])
	{
		full_path = build_executable_path(dirs[i], command);
		if (full_path && access(full_path, X_OK) == 0)
		{
			strarray_delete_all(dirs);
			return (full_path);
		}
		if (full_path)
			free(full_path);
	}
	strarray_delete_all(dirs);
	return (NULL);
}

/*
 * Finds the executable path for a command.
 */
char	*find_executable(char *command, t_context *ctxt)
{
	if (str_char(command, '/'))
		return (str_dup(command, -1));
	return (search_in_path(command, ctxt));
}
