/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 14:31:49 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/23 18:01:36 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>

#include "error.h"
#include "helpers.h"
#include "constants.h"
#include "environment.h"

/*
 * Prints current working directory.
 */
int	builtin_pwd(t_context *ctxt, t_command *command,
	t_child_memory *child_memory)
{
	char	*path;

	(void)ctxt;
	(void)command;
	(void)child_memory;
	path = get_env(ctxt, "PWD");
	// path = getcwd(NULL, 0);
	if (!path)
		return (error_errno((char *)"pwd", (char *)"getcwd"));
	write(1, path, str_len(path));
	write(1, "\n", 1);
	// free(path);
	return (EX_OK);
}
