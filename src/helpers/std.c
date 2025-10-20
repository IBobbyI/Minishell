/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   std.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:43:10 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/22 14:43:39 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	init_std(int *std_backup)
{
	std_backup[0] = -1;
	std_backup[1] = -1;
	std_backup[2] = -1;
}

void	save_std(int *std_backup)
{
	std_backup[0] = dup(STDIN_FILENO);
	std_backup[1] = dup(STDOUT_FILENO);
	std_backup[2] = dup(STDERR_FILENO);
}

void	restore_std(int *std_backup)
{
	if (std_backup[0] != -1)
	{
		dup2(std_backup[0], STDIN_FILENO);
		close(std_backup[0]);
	}
	if (std_backup[1] != -1)
	{
		dup2(std_backup[1], STDOUT_FILENO);
		close(std_backup[1]);
	}
	if (std_backup[2] != -1)
	{
		dup2(std_backup[2], STDERR_FILENO);
		close(std_backup[2]);
	}
}
