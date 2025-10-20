/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 16:30:16 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:20:29 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "constants.h"
#include "error.h"
#include "execution.h"
#include "helpers.h"
#include "main.h"
#include "types.h"
#include "builtins.h"

static void	restore_term_and_free(t_child_memory *memory)
{
	restore_terminal(memory->context);
	free_child_memory(memory);
}

/*
 * Parses exit code from argument.
 */
static int	parse_exit_code_from_arg(const char *arg,
		t_child_memory *child_memory, char **av)
{
	char	*u;
	int		code;

	u = unquote_all(arg);
	if (!is_numeric(u))
	{
		error_with_arg("exit", (char *)arg, "numeric argument required");
		free(u);
		strarray_delete_all(av);
		restore_term_and_free(child_memory);
		exit(2);
	}
	code = a_to_i(u) % 256;
	free(u);
	return (code);
}

/*
 * Helper to exit with a specific code.
 */
static void	exit_with_code(int code, t_child_memory *child_memory)
{
	restore_term_and_free(child_memory);
	exit(code);
}

/*
 * Validates arguments and gets exit code.
 */
static int	validate_and_get_exit_code(t_context *ctxt, t_command *cmd,
		t_child_memory *child_memory, char **av)
{
	int	exit_code;

	exit_code = ctxt->last_exit_status;
	if (cmd->argc > 1)
	{
		exit_code = parse_exit_code_from_arg(av[1], child_memory, av);
		if (cmd->argc > 2)
		{
			error_msg("exit", "too many arguments");
			strarray_delete_all(av);
			exit_with_code(EX_GENERAL, child_memory);
		}
	}
	return (exit_code);
}

/*
 * Exits the shell.
 */
int	builtin_exit(t_context *ctxt, t_command *cmd, t_child_memory *child_memory)
{
	char	**av;
	int		exit_code;

	printf("exit\n");
	av = strlist_to_array(cmd->argv, cmd->argc, dup_without_quotes);
	if (!av)
		exit_with_code(ctxt->last_exit_status, child_memory);
	exit_code = validate_and_get_exit_code(ctxt, cmd, child_memory, av);
	strarray_delete_all(av);
	exit_with_code(exit_code, child_memory);
	return (EX_OK);
}
