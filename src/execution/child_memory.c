/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_memory.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 21:29:51 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 18:25:23 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "helpers.h"
#include "main.h"
#include "types.h"

void	free_child_and_argv(t_child_memory *memory, char **argv)
{
	strarray_delete_all(argv);
	free_child_memory(memory);
}

/*
 * Frees memory allocated for child process.
 */
void	free_child_memory(t_child_memory *memory)
{
	strlist_delete_all(&memory->input);
	command_delete_array(memory->commands);
	destroy_context(memory->context);
}

/*
 * Initializes child memory structure.
 */
void	get_child_memory(t_child_memory *memory, t_context *ctxt,
		t_command *commands, t_strlist *input)
{
	*memory = (t_child_memory){ctxt, commands, input};
}
