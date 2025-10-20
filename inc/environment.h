/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 19:33:01 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/21 17:50:01 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENVIRONMENT_H
# define ENVIRONMENT_H

# include "types.h"

void			update_envp(t_context *ctxt);
void			destroy_env(t_context *ctxt);
void			load_env(t_context *ctxt, char **envp);

int				is_varname_end(char c);
char			*get_env(t_context *ctxt, char *name);
void			set_env(t_context *ctxt, char *name_and_value);
void			unset_env(t_context *ctxt, char *name);

#endif /* ENVIRONMENT_H */
