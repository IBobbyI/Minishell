/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constants.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 17:40:33 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/21 13:23:39 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONSTANTS_H
# define CONSTANTS_H

# define PROMPT	"$> "						/* Shell prompt */
# define HEREDOC_PROMPT	"> "				/* Heredoc prompt */

# define BUFFER_SIZE 1024					/* Used for heredoc read */

/* Standard shell exit codes we will use consistently */
# define EX_OK				0				/* Success */
# define EX_GENERAL			1				/* General failure */
# define EX_MISUSE			2				/* Syntax errors */
# define EX_CANNOT_EXEC		126				/* Permission denied or directory */
# define EX_NOT_FOUND		127				/* Command not found */
# define EX_SIGINT			130				/* SIGINT */

/* Constants used in lexer to check states while parsing */
# define NORMAL 0
# define IN_SINGLE_QUOTE 1
# define IN_DOUBLE_QUOTE 2

#endif /* CONSTANTS_H */
