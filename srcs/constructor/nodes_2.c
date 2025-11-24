/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 01:31:34 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/12 02:38:03 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "build_tree.h"
#include "utils.h"
#include "exec.h"

t_tree	*subshell_constr(t_data *data)
{
	t_tree	*node;

	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = SUBSHELL;
	return (node);
}

t_tree	*pipe_constr(t_data *data, int pipeline)
{
	t_tree	*node;

	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = PIPE;
	node->pipeline = pipeline;
	return (node);
}

t_tree	*heredoc_constr(t_data *data, char **tokens)
{
	t_tree	*node;
	char	*temp;

	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = HERE_DOC;
	node->elements = ft_arrdup(tokens);
	if (node->elements == NULL)
		panic_exit(data, errno);
	temp = ft_strjoin(node->elements[1], "\n");
	if (temp == NULL)
		panic_exit(data, errno);
	free(node->elements[1]);
	node->elements[1] = temp;
	temp = NULL;
	node->hd_fd = here_doc(node->elements[1], data);
	return (node);
}

t_tree	*redir_constr(t_data *data, char **tokens)
{
	t_tree	*node;

	if (ft_strcmp(tokens[0], "<<") == MATCH)
		return (heredoc_constr(data, tokens));
	node = malloc(sizeof(t_tree));
	if (node == NULL)
		panic_exit(data, errno);
	ft_memset(node, 0, sizeof(t_tree));
	node->type = REDIR;
	node->elements = ft_arrdup(tokens);
	if (node->elements == NULL)
		panic_exit(data, errno);
	return (node);
}
