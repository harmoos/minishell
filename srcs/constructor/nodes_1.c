/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 01:12:03 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/09 01:01:41 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"
#include "build_tree.h"

t_tree	*and_constr(t_data *data)
{
	t_tree	*node;

	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = LOG_AND;
	return (node);
}

t_tree	*or_constr(t_data *data)
{
	t_tree	*node;

	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = LOG_OR;
	return (node);
}

t_tree	*exec_constr(t_data *data, char **cmds)
{
	t_tree	*node;

	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = EXEC;
	node->elements = ft_arrdup(cmds);
	if (node->elements == NULL)
		panic_exit(data, errno);
	return (node);
}
