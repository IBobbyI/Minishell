/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 14:37:27 by ipafnuto          #+#    #+#             */
/*   Updated: 2025/09/22 12:38:21 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#include "helpers.h"
#include "error.h"
#include "constants.h"

int	open_out(char *filename, int append)
{
	int	fd;

	if (append)
		fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else
		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		(void)error_errno_path((char *)"open", filename);
		return (-1);
	}
	return (fd);
}

/*
 * Duplicates file descriptor and closes the original.
 */
int	dup2_and_close(int fd1, int fd2)
{
	if (dup2(fd1, fd2) < 0)
	{
		(void)error_syscall((char *)"dup2");
		return (-1);
	}
	if (close(fd1))
	{
		(void)error_syscall((char *)"close");
		return (-1);
	}
	return (EX_OK);
}

/*
 * Opens a file and prints error message on failure.
 */
static int	open_with_message(char *path, int oflag)
{
	int	fd;

	fd = open(path, oflag);
	if (fd < 0)
		(void)error_errno_path((char *)"open", path);
	return (fd);
}

/*
 * Reads the first word from a file up to a maximum size.
 * Opens the file, reads content, and extracts the first word.
 */
char	*read_first_word(char *path, size_t max_size)
{
	char	*word;
	int		fd;
	size_t	read_index;
	ssize_t	read_bytes;

	fd = open_with_message(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	word = malloc((max_size + 1) * sizeof(char));
	read_index = 0;
	read_bytes = 1;
	while (read_bytes > 0 && read_index < max_size)
	{
		read_bytes = read(fd, word + read_index, max_size);
		if (read_bytes > 0)
			read_index += read_bytes;
	}
	word[read_index] = '\0';
	str_cut_first_word(word);
	close(fd);
	if (read_bytes >= 0)
		return (word);
	(void)error_errno((char *)"read", path);
	free(word);
	return (NULL);
}
