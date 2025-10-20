/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 14:38:09 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/23 17:43:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>

#include "error.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "constants.h"
#include "environment.h"

/*
 * Checks arguments for cd command.
 */
static int	check_arguments(t_context *ctxt, t_command *command, char **home)
{
	if (command->argc == 1)
	{
		*home = get_env(ctxt, "HOME");
		if (!*home || *home[0] == '\0')
		{
			(void)error_msg((char *)"cd", (char *)"HOME not set");
			return (EX_GENERAL);
		}
	}
	else if (command->argc > 2)
	{
		(void)error_msg((char *)"cd", (char *)"too many arguments");
		return (EX_GENERAL);
	}
	return (EX_OK);
}

/*
 * Sets OLDPWD and PWD environment variables.
 */
static void	set_env_directories(t_context *ctxt, char *old_pwd, char *new_pwd)
{
	char	*tmp;

	tmp = str_cat("OLDPWD=", old_pwd);
	set_env(ctxt, tmp);
	free(tmp);
	tmp = str_cat("PWD=", new_pwd);
	set_env(ctxt, tmp);
	free(tmp);
}

/*
 * Changes current directory.
 */
int	builtin_cd(t_context *ctxt, t_command *command,
	t_child_memory *child_memory)
{
	char	*path;
	char	*old_pwd;
	char	*new_pwd;

	(void)child_memory;
	if (check_arguments(ctxt, command, &path) != 0)
		return (EX_GENERAL);
	if (command->argc > 1)
		path = command->argv->next->value;
	old_pwd = get_env(ctxt, "PWD");
	if (chdir(path) < 0)
	{
		if (path)
			error_errno((char *)"cd", path);
		else
			error_errno((char *)"cd", NULL);
		// smart_free((void **)&old_pwd);
		return (EX_GENERAL);
	}
	new_pwd = getcwd(NULL, 0);
	if (old_pwd && new_pwd)
		set_env_directories(ctxt, old_pwd, new_pwd);
	// smart_free((void **)&old_pwd);
	smart_free((void **)&new_pwd);
	return (EX_OK);
}
