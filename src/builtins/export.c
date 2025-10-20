/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 17:22:33 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:40:08 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "types.h"
#include "helpers.h"
#include "main.h"
#include "environment.h"
#include "builtins.h"
#include "constants.h"

/* Checks if assignment syntax is valid.
 * Prints an env variable according to the
 * VARIABLE=VALUE format
*/
int	valid_assign_syntax(char *s)
{
	size_t	name_len;

	if (!ident_parse_name_len(s, &name_len))
		return (EX_OK);
	if (s[name_len] == '\0')
		return (EX_GENERAL);
	if (s[name_len] == '=')
		return (EX_GENERAL);
	return (EX_OK);
}

/*
 * Checks if unset name is valid.
 */
int	valid_unset_name(char *s)
{
	size_t	name_len;

	if (!ident_parse_name_len(s, &name_len))
		return (EX_OK);
	return (s[name_len] == '\0');
}

/*
 * Prints variable in export format.
 */
void	print_variable(char *name, size_t name_len, char *value)
{
	write(1, "declare -x ", 11);
	write(1, name, name_len);
	write(1, "=", 1);
	write_escaped_value(value);
	write(1, "\n", 1);
}

/*
 * Prints all exported variables.
 */
void	print_export(t_context *ctxt)
{
	char		**vars;
	size_t		n;
	size_t		i;
	char		*eq;

	n = strlist_size(ctxt->env);
	vars = strlist_to_array(ctxt->env, n, NULL);
	sort_strarray(vars);
	i = 0;
	while (vars && vars[i])
	{
		eq = str_char(vars[i], '=');
		if (!eq)
		{
			write(1, "declare -x ", 11);
			write(1, vars[i], str_len(vars[i]));
			write(1, "\n", 1);
		}
		else
			print_variable(vars[i], (size_t)(eq - vars[i]), eq + 1);
		i++;
	}
	strarray_delete_all(vars);
}

/*
 * Implements the export builtin command.
 * Prints exported variables if no arguments, otherwise sets them.
 */
int	builtin_export(t_context *ctxt, t_command *command,
	t_child_memory *child_memory)
{
	t_strlist	*av;
	int			status;

	(void)child_memory;
	if (command->argc == 1)
	{
		print_export(ctxt);
		return (EX_OK);
	}
	status = 0;
	av = command->argv->next;
	while (av)
	{
		if (!valid_assign_syntax(av->value))
		{
			print_invalid_identifier(av->value);
			status = 1;
		}
		else
			set_env(ctxt, av->value);
		av = av->next;
	}
	return (status);
}
