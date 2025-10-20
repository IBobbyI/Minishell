/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 13:42:51 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:12:16 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

#include "constants.h"
#include "error.h"

/* minishell: syntax error near unexpected token `token' */
int	error_syntax(char *token)
{
	char	*shown;

	if (token && *token)
		shown = token;
	else
		shown = "newline";
	prefix();
	write_all(STDERR_FILENO, "syntax error near unexpected token `");
	write_all(STDERR_FILENO, shown);
	write_all(STDERR_FILENO, "'\n");
	return (EX_MISUSE);
}
