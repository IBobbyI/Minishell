/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:19:54 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 12:54:24 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "redirections.h"

t_redir	*redir_new(t_operator type, char *file, int quoted)
{
	t_redir	*r;

	r = malloc(sizeof(t_redir));
	if (!r)
		return (NULL);
	r->type = type;
	r->file = file;
	r->next = NULL;
	r->quoted = quoted;
	return (r);
}

void	redir_add_back(t_redir **lst, t_redir *new_node)
{
	t_redir	*cur;

	if (!new_node)
		return ;
	if (!*lst)
	{
		*lst = new_node;
		return ;
	}
	cur = *lst;
	while (cur->next)
		cur = cur->next;
	cur->next = new_node;
}

void	redir_delete_all(t_redir **lst)
{
	t_redir	*cur;
	t_redir	*next;

	if (!lst)
		return ;
	cur = *lst;
	while (cur)
	{
		next = cur->next;
		if (cur->file)
			free(cur->file);
		free(cur);
		cur = next;
	}
	*lst = NULL;
}

void	add_redirection(t_command *cmd, t_operator type, char *file, int quoted)
{
	t_redir	*r;

	r = redir_new(type, file, quoted);
	if (!r)
	{
		free(file);
		return ;
	}
	redir_add_back(&cmd->redirections, r);
}
