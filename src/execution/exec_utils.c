/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:12:17 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 14:48:07 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "execution.h"
#include "helpers.h"
#include "builtins.h"

/*
 * Removes quotes from argument list.
 */
void	remove_quotes(int ac, t_strlist *av)
{
	char	*new;

	while (ac--)
	{
		new = dup_without_quotes(av->value);
		free(av->value);
		av->value = new;
		av = av->next;
	}
}

/*
 * Duplicates string without quotes.
 */
char	*dup_without_quotes(char *s)
{
	if (is_quote(s[0]))
		return (str_dup(s + 1, str_len(s) - 2));
	else
		return (str_dup(s, -1));
}

/*
 * Removes empty arguments from command argv.
 */
void	remove_empty_args(t_command *command)
{
	while (command->argv && (!command->argv->value || !*command->argv->value))
	{
		command->argv = command->argv->next;
		command->argc--;
	}
}

/*
 * Gets builtin function pointer if command is builtin.
 */
t_builtin	*get_builtin(char *command)
{
	const char			*names[7] = {"cd", "echo", "env", "export",
		"pwd", "unset", "exit"};
	size_t				i;
	size_t				match_len;
	t_builtin *const	funcs[7] = {builtin_cd, builtin_echo, builtin_env,
		builtin_export, builtin_pwd, builtin_unset, builtin_exit};

	i = 0;
	match_len = 0;
	while (i < 7)
	{
		match_len = str_match_until(command, (char *)names[i]);
		if (match_len == str_len((char *)names[i])
			&& command[match_len] == '\0')
			return (funcs[i]);
		i++;
	}
	return (NULL);
}
