/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_exit_code.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 13:57:22 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/11 14:39:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

/*
 * Writes exit code as string to buffer.
 */
void	write_exit_code(int code, char dest[4])
{
	size_t	i;
	size_t	j;

	i = 4;
	while (i--)
	{
		dest[i] = code % 10 + '0';
		code /= 10;
		if (!code)
			break ;
	}
	j = 0;
	while (i < 4)
	{
		dest[j] = dest[i];
		j++;
		i++;
	}
	dest[j] = '\0';
}
