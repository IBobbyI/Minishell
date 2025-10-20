/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_invalid.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:42:51 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:10:21 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "constants.h"
#include "error.h"

/* minishell: builtin: `ident': not a valid identifier */
int	error_invalid_identifier(char *builtin, char *ident)
{
	prefix();
	if (builtin && *builtin)
	{
		write_all(STDERR_FILENO, builtin);
		write_all(STDERR_FILENO, ": ");
	}
	write_byte(STDERR_FILENO, '`');
	if (ident && *ident)
		write_all(STDERR_FILENO, ident);
	write_byte(STDERR_FILENO, '\'');
	write_all(STDERR_FILENO, ": not a valid identifier\n");
	return (EX_GENERAL);
}
