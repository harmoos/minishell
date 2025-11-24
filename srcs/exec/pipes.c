/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <marvin@42.fr> 	                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 18:29:03 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 23:18:29 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"
#include "exec.h"

void	close_all_fds(t_data *data)
{
	if (data->cmd_nbr > 0 && data->pipeline > 1)
	{
		close(data->pipes[0][RD]);
		close(data->pipes[0][WR]);
	}
	close(data->pipes[1][RD]);
	close(data->pipes[1][WR]);
}

void	solve_pipes_child(t_data *data)
{
	if (data->cmd_nbr < data->pipeline)
	{
		if (dup2(data->pipes[data->pipe_next][WR], STDOUT_FILENO) == -1)
			panic_exit(data, errno);
	}
	if (data->cmd_nbr > 0)
	{
		if (dup2(data->pipes[data->pipe_curr][RD], STDIN_FILENO) == -1)
			panic_exit(data, errno);
	}
	close_all_fds(data);
}

static void	managing_fds(t_tree *node, t_data *data)
{
	if (node->left->type == PIPE)
		run_tree(node->left, data);
	if (node->left->type == EXEC)
	{
		data->pipe_curr = data->cmd_nbr % 2;
		data->pipe_next = (data->cmd_nbr + 1) % 2;
		if (pipe(data->pipes[data->pipe_next]) == -1)
			panic_exit(data, errno);
		run_tree(node->left, data);
	}
	data->pipe_curr = data->cmd_nbr % 2;
	data->pipe_next = (data->cmd_nbr + 1) % 2;
	if (data->cmd_nbr < data->pipeline && data->pipeline > 1
		&& pipe(data->pipes[data->pipe_next]) == -1)
		panic_exit(data, errno);
	if (node->right)
		run_tree(node->right, data);
	if (data->cmd_nbr < data->pipeline)
	{
		close(data->pipes[data->pipe_curr][RD]);
		close(data->pipes[data->pipe_curr][WR]);
	}
}

void	run_pipe(t_tree *node, t_data *data)
{
	if (node->left->type == EXEC)
		node->left->pipeline = IN_PIPELINE;
	if (node->right->type == EXEC)
		node->right->pipeline = IN_PIPELINE;
	if (node->pipeline)
	{
		data->pipeline = node->pipeline;
		data->pids = malloc(sizeof(pid_t) * (data->pipeline + 1));
		if (data->pids == NULL)
			panic_exit(data, errno);
	}
	managing_fds(node, data);
	if (node->pipeline)
	{
		close_all_fds(data);
		wait_processes(data);
		free(data->pids);
		data->pids = NULL;
		data->cmd_nbr = 0;
		data->pipeline = 0;
	}
}
