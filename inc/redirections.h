/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:18:24 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 13:24:36 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REDIRECTIONS_H
# define REDIRECTIONS_H

# include "types.h"

/* Redirection list helpers */
t_redir	*redir_new(t_operator type, char *file, int quoted);
void	redir_add_back(t_redir **lst, t_redir *new_node);
void	redir_delete_all(t_redir **lst);

/* Build helper */
void	add_redirection(t_command *cmd, t_operator type, char *file,
			int quoted);

/* Processing (left-to-right) */
int		process_redirections(t_context *ctxt, t_command *command);

#endif /*REDIRECTIONS_H*/
