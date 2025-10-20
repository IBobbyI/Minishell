/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 03:11:21 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 14:45:38 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HELPERS_H
# define HELPERS_H

# include <stddef.h>

# include "types.h"

void		init_std(int *std_backup);
void		save_std(int *std_backup);
void		restore_std(int *std_backup);

int			is_space(char c);
int			is_num(char c);
int			is_alpha(char c);
int			is_quote(char c);
int			is_varname(char c);

size_t		str_len(char *s);
char		*str_dup(char *s, size_t len);
int			str_has_prefix(char *s, char *prefix);
void		str_replace_region(char	**src, char *sub, size_t start, size_t end);
void		str_trim(char *s);

int			has_quotes(char *s);
void		str_cut_first_word(char	*s);
char		*str_cpy(char *dest, const char *src);
char		*str_cat(char *s1, char *s2);
size_t		str_match_until(char *s1, char *s2);
char		*str_char(char *s, char c);

size_t		strarray_size(char **array);
void		strarray_delete_all(char **array);
char		**strarray_dup(char **array);

t_strlist	*strlist_new(char *value);
int			strlist_size(t_strlist *lst);
void		strlist_add_back(t_strlist **lst, t_strlist *new);
void		strlist_delete(t_strlist **e);
void		strlist_delete_all(t_strlist **lst);

char		*strlist_remove(t_strlist **e);
void		strlist_insert_sublist(t_strlist *e, t_strlist *sublist);
t_strlist	*strlist_split_word(t_strlist *e, size_t start, size_t end);
char		**strlist_to_array(
				t_strlist *e, size_t size, char *(*creator)(char *));
t_strlist	*strlist_from_array(char **array);

int			open_out(char *filename, int append);
int			dup2_and_close(int fd1, int fd2);
char		*read_first_word(char *path, size_t max_size);

int			print_error(char *s);
int			print_on_error(int code, int error_code, char *message);

void		write_exit_code(int code, char dest[4]);

void		smart_free(void	**ptr);
char		**split(char *s, char c);
char		*i_to_a(int n);
int			a_to_i(char *str);

#endif /* HELPERS_H */
