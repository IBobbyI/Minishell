/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   itoa.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 16:30:15 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/15 18:02:50 by ipafnuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

/*
 * Calculates the length of an integer as string.
 */
static size_t	nb_len(int nb)
{
	int	len;

	len = 0;
	if (nb <= 0)
		len++;
	while (nb)
	{
		len++;
		nb = nb / 10;
	}
	return (len);
}

/*
 * Converts an integer to its string representation.
 * Handles negative numbers and allocates memory for the result.
 */
char	*i_to_a(int n)
{
	int		len;
	char	*num;
	long	nb;

	len = nb_len(n);
	nb = n;
	num = malloc(sizeof(char) * len + 1);
	if (!num)
		return (NULL);
	if (nb < 0)
	{
		num[0] = '-';
		nb = -nb;
	}
	if (nb == 0)
		num[0] = '0';
	num[len--] = '\0';
	while (nb)
	{
		num[len] = nb % 10 + '0';
		len--;
		nb = nb / 10;
	}
	return (num);
}
