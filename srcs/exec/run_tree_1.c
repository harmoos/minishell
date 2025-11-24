/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_tree_1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 19:49:17 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/12 02:08:09 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"
#include "exec.h"
#include "builtins.h"
#include "signals.h"

static void	child_exec(t_tree *node, t_data *data)
{
	data->ex_flag = true;
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	if (g_sig_received)
		data->ex_stat = 130;
	if (node->pipeline)
		solve_pipes_child(data);
	if (node->left)
		run_tree(node->left, data);
	if (g_sig_received)
		panic_exit(data, data->ex_stat);
	if (check_builtins_fork(node->elements, data))
		exit_close(data, NULL, false, true);
	node->elements[0] = check_cmds_access(node->elements[0], data);
	if (data->env_tab == NULL)
		return ;
	if (execve(node->elements[0], node->elements, data->env_tab) == -1)
		panic_exit(data, errno);
}

static void	run_exec(t_tree *node, t_data *data)
{
	pid_t	pid;

	node->elements = start_parsing(data, node->elements);
	if (node->elements == NULL)
		return ;
	if (check_builtins_nofork(node, node->elements, data))
		return ;
	pid = fork();
	if (pid == -1)
		panic_exit(data, errno);
	if (pid == 0)
		child_exec(node, data);
	else
	{
		if (node->pipeline != IN_PIPELINE)
			simple_wait(pid, data);
		else
		{
			data->pids[data->cmd_nbr] = pid;
			data->cmd_nbr++;
		}
	}
}

static void	run_redir(t_tree *node, t_data *data)
{
	node->elements = start_parsing(data, node->elements);
	if (node->left)
		run_tree(node->left, data);
	if (ft_strncmp(node->elements[0], "<", 1) == MATCH)
		redir_in(node, data);
	else if (ft_strncmp(node->elements[0], ">", 1) == MATCH)
	{
		if (ft_strcmp(node->elements[0], ">") == MATCH)
			redir_out_creat(node, data);
		else if (ft_strcmp(node->elements[0], ">>") == MATCH)
			redir_out_append(node, data);
	}
}

static void	run_subshell(t_tree *node, t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		panic_exit(data, errno);
	if (pid == 0)
	{
		run_tree(node->left, data);
		exit_close(data, NULL, false, false);
	}
	else
		simple_wait(pid, data);
}

void	run_tree(t_tree *node, t_data *data)
{
	if (node == NULL)
		return ;
	if (node->type == SUBSHELL)
		run_subshell(node, data);
	else if (node->type == PIPE)
		run_pipe(node, data);
	else if (node->type == LOG_AND)
	{
		run_tree(node->left, data);
		if (data->ex_stat != 0)
			return ;
		run_tree(node->right, data);
	}
	else if (node->type == LOG_OR)
	{
		run_tree(node->left, data);
		if (data->ex_stat == 0)
			return ;
		run_tree(node->right, data);
	}
	else if (node->type == REDIR || node->type == HERE_DOC)
		run_redir(node, data);
	else if (node->type == EXEC)
		run_exec(node, data);
}
