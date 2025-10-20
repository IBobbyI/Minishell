/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_checks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 17:26:23 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <signal.h>
#include <stdbool.h>

#include "constants.h"
#include "execution.h"
#include "helpers.h"
#include "input.h"
#include "main.h"
#include "parsing.h"
#include "types.h"

/*
 * Checks if the input is empty or null.
 */
bool	is_input_empty(t_strlist *input)
{
	if (!input)
		return (true);
	if (input->value && str_len(input->value) == 0)
		return (true);
	return (false);
}

/*
 * Cleans up the input list by deleting all nodes.
 */
void	cleanup_input(t_strlist **input)
{
	strlist_delete_all(input);
}

/*
 * Cleans up the tokens list by deleting all nodes.
 */
void	cleanup_tokens(t_strlist **tokens)
{
	strlist_delete_all(tokens);
}
