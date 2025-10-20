/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dequote.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 21:24:04 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 12:45:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "helpers.h"
#include "types.h"
#include "constants.h"

/*
 * Allocates a buffer for the output string based on input length.
 */
static char	*alloc_out_buf(const char *s)
{
	size_t	len;

	len = str_len((char *)s);
	return ((char *)malloc(sizeof(char) * (len + 1)));
}

/*
 * Toggles quote state if the character is a quote.
 * Returns 1 if toggled, 0 otherwise.
 */
static int	toggle_if_quote(char ch, int *in_sq, int *in_dq)
{
	if (ch == '\'' && !*in_dq)
	{
		*in_sq = !*in_sq;
		return (1);
	}
	if (ch == '\"' && !*in_sq)
	{
		*in_dq = !*in_dq;
		return (1);
	}
	return (EX_OK);
}

/*
 * Processes the input string to remove quotes, respecting quote context.
 */
static void	process_dequote_loop(const char *s, char *out,
		t_dequote_state *state)
{
	while (s[state->i])
	{
		if (toggle_if_quote(s[state->i], &state->in_sq, &state->in_dq))
		{
			state->i++;
			continue ;
		}
		out[state->o++] = s[state->i++];
	}
}

/*
 *Allocate a new string with all quotes removed while
 * respecting quote context.
 */
char	*dequote_value(const char *s)
{
	t_dequote_state	state;
	char			*out;

	if (!s)
		return (NULL);
	out = alloc_out_buf(s);
	if (!out)
		return (NULL);
	state.i = 0;
	state.o = 0;
	state.in_sq = 0;
	state.in_dq = 0;
	process_dequote_loop(s, out, &state);
	out[state.o] = '\0';
	return (out);
}
