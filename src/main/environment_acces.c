/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_acces.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:21:24 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/13 09:25:52 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "types.h"
#include "helpers.h"

/*
 * Checks if the character marks the end of a variable name.
 * Returns true if c is null or '='.
 */
int	is_varname_end(char c)
{
	return (c == '\0' || c == '=');
}

/*
 * Retrieves the value of an environment variable.
 * Searches the env list for the variable name.
 * Returns the value or empty string if not found.
 */
char	*get_env(t_context *ctxt, char *name)
{
	t_strlist	*variable;
	size_t		after_name;

	variable = ctxt->env;
	while (variable)
	{
		after_name = str_has_prefix(variable->value, name);
		if (is_varname_end(
				variable->value[after_name]))
			break ;
		variable = variable->next;
	}
	if (!variable)
		return ("");
	return (variable->value
		+ after_name + (variable->value[after_name] == '='));
}

/*
 * Sets an environment variable.
 * If the variable exists, deletes it.
 * Adds the new name_and_value to the env list.
 * Marks envp as needing update.
 */
void	set_env(t_context *ctxt, char *name_and_value)
{
	t_strlist	**old_variable;
	char		*name;
	size_t		after_name;
	size_t		i;

	i = 0;
	while (name_and_value[i] && name_and_value[i] != '=')
		i++;
	name = str_dup(name_and_value, i);
	old_variable = &ctxt->env;
	while ((*old_variable))
	{
		after_name = str_match_until(name, (*old_variable)->value);
		if (!name[after_name]
			&& is_varname_end((*old_variable)->value[after_name]))
			break ;
		old_variable = &(*old_variable)->next;
	}
	free(name);
	if ((*old_variable))
		strlist_delete(old_variable);
	strlist_add_back(
		&ctxt->env,
		strlist_new(str_dup(name_and_value, -1)));
	ctxt->envp_needs_update = 1;
}

/*
 * Unsets an environment variable.
 * Searches for the variable and deletes it if found.
 * Marks envp as needing update.
 */
void	unset_env(t_context *ctxt, char *name)
{
	t_strlist	**variable;
	size_t		after_name;

	variable = &ctxt->env;
	while ((*variable))
	{
		after_name = str_has_prefix((*variable)->value, name);
		if (after_name
			&& is_varname_end((*variable)->value[after_name]))
			break ;
		variable = &(*variable)->next;
	}
	if ((*variable))
		strlist_delete(variable);
	ctxt->envp_needs_update = 1;
}
