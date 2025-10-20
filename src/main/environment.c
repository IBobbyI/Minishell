/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 21:17:58 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:02:37 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "helpers.h"

/*
 * Updates the envp array if it needs update.
 * Deletes the old envp and creates a new one from the env list.
 */
void	update_envp(t_context *ctxt)
{
	if (ctxt->envp_needs_update)
	{
		strarray_delete_all(ctxt->envp);
		ctxt->envp = strlist_to_array(ctxt->env, -1, NULL);
		ctxt->envp_needs_update = 0;
	}
}

/*
 * Destroys the environment.
 * Deletes the envp array and the env list.
 */
void	destroy_env(t_context *ctxt)
{
	t_strlist	**tmp;

	tmp = &ctxt->env;
	strarray_delete_all(ctxt->envp);
	strlist_delete_all(tmp);
}

/*
 * Loads the environment from envp.
 * Creates env list from envp array.
 * Creates envp array from the list.
 * Sets update flag to false.
 */
void	load_env(t_context *ctxt, char **envp)
{
	ctxt->env = strlist_from_array(envp);
	ctxt->envp = strlist_to_array(ctxt->env, -1, NULL);
	ctxt->envp_needs_update = 0;
}
