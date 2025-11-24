/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/16 19:38:43 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 13:15:25 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"

void	free_mem_list(t_list **list)
{
	void	*next;

	while (*list != NULL)
	{
		next = (*list)->next;
		if ((*list)->content_dbl)
			free_double_arr(&((*list)->content_dbl));
		free(*list);
		*list = next;
	}
	*list = NULL;
}

void	free_env_list(t_env **list)
{
	t_env	*next;

	while (*list != NULL)
	{
		next = (*list)->next;
		free((*list)->line);
		(*list)->line = NULL;
		free(*list);
		*list = next;
	}
	*list = NULL;
}

void	free_double_arr(char ***arr)
{
	int	i;

	i = 0;
	while (*arr && (*arr)[i])
	{
		free((*arr)[i]);
		(*arr)[i] = NULL;
		i++;
	}
	if (*arr)
		free(*arr);
	*arr = NULL;
}

void	free_tree(t_tree **node)
{
	if (!node || *node == NULL)
		return ;
	if ((*node)->type == HERE_DOC)
		close((*node)->hd_fd);
	if ((*node)->left)
		free_tree(&((*node)->left));
	if ((*node)->right)
		free_tree(&((*node)->right));
	if ((*node)->elements)
		free_double_arr(&((*node)->elements));
	free(*node);
	*node = NULL;
}

void	panic_exit(t_data *data, int err)
{
	if (err)
		data->ex_stat = err;
	if (data->env_tab)
		free_double_arr(&(data->env_tab));
	if (data->args)
		free_double_arr(&(data->args));
	if (data->var)
		free_double_arr(&(data->var));
	if (data->line)
		free(data->line);
	if (data->env_cp)
		free_env_list(&(data->env_cp));
	if (data->paths)
		free_double_arr(&(data->paths));
	if (data->mem_list)
		free_mem_list(&(data->mem_list));
	if (data->root)
		free_tree(&(data->root));
	if (data->pids)
		free(data->pids);
	exit(data->ex_stat);
}
