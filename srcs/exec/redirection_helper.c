/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_helper.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 02:06:52 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/08 01:33:54 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "exec.h"
#include "utils.h"

void	redir_in(t_tree *node, t_data *data)
{
	int	fd;

	fd = -1;
	if (ft_strcmp(node->elements[0], "<<") == MATCH)
		fd = node->hd_fd;
	else if (ft_strcmp(node->elements[0], "<") == MATCH)
	{
		fd = open(node->elements[1], O_RDONLY);
		if (fd == -1)
		{
			err_message("minishell: ");
			perror(node->elements[1]);
			if (data->ex_flag)
				panic_exit(data, 1);
			data->ex_stat = 1;
		}
	}
	if (fd > -1 && data->cmd_nbr != -1 && dup2(fd, STDIN_FILENO) == -1)
		panic_exit(data, errno);
	else if (fd > -1)
		close(fd);
}

void	redir_out_append(t_tree *node, t_data *data)
{
	int	fd;

	fd = open(node->elements[1], O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		err_message("minishell: ");
		perror(node->elements[1]);
		if (data->ex_flag)
			panic_exit(data, 1);
		data->ex_stat = 1;
	}
	if (fd > -1 && data->cmd_nbr != -1 && dup2(fd, STDOUT_FILENO) == -1)
		panic_exit(data, errno);
	else if (fd > -1)
		close(fd);
}

void	redir_out_creat(t_tree *node, t_data *data)
{
	int	fd;

	fd = open(node->elements[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		err_message("minishell: ");
		perror(node->elements[1]);
		if (data->ex_flag)
			panic_exit(data, 1);
		data->ex_stat = 1;
	}
	if (fd > -1 && data->cmd_nbr != -1 && dup2(fd, STDOUT_FILENO) == -1)
		panic_exit(data, errno);
	else if (fd > -1)
		close(fd);
}
