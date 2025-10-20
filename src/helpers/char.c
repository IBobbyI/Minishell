/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 15:23:48 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 12:47:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Note: may need to include more characters - check bash behaviour. */
/*
 * Checks if character is a space or tab.
 */
int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

/*
 * Checks if character is a digit.
 */
int	is_num(char c)
{
	return (c >= '0' && c <= '9');
}

int	is_alpha(char c)
{
	c |= 0x20;
	return (c >= 'a' && c <= 'z');
}

/*
 * Checks if character is a quote.
 */
int	is_quote(char c)
{
	return (c == '\'' || c == '\"');
}

/*
 * Checks if character is valid for variable name.
 */
int	is_varname(char c)
{
	return (is_num(c) || ((c | 0x20) >= 'a' && (c | 0x20) <= 'z') || c == '_');
}
