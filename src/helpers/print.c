/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 16:35:45 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 12:19:38 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>

#include "helpers.h"
#include "constants.h"

/*
 * Prints error message to stderr and returns 1.
 */
int	print_error(char *s)
{
	write(STDERR_FILENO, s, str_len(s));
	return (EX_GENERAL);
}

/*
 * Prints error message if code matches error_code.
 */
int	print_on_error(int code, int error_code, char *message)
{
	if (code == error_code)
		perror(message);
	return (code);
}
