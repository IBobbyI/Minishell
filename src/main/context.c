/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   context.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 22:26:50 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 17:15:45 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "types.h"
#include "helpers.h"
#include "environment.h"

/*
 * Destroys the context, freeing allocated memory.
 * Frees my_pid and destroys the environment.
 */
void	destroy_context(t_context *ctxt)
{
	free(ctxt->my_pid);
	destroy_env(ctxt);
}
