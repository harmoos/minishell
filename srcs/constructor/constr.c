/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constr.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 01:50:57 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/12 05:24:48 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "build_tree.h"
#include "utils.h"
#include "parsing.h"

static t_tree	*redirections(char **tokens, t_tree *node, t_data *data)
{
	int		size;
	char	**redir;
	char	**rest;

	size = ft_arrlen(tokens);
	if (size == 0 || data->panic)
		return (NULL);
	if (size == 2)
	{
		node = redir_constr(data, tokens);
		node->left = NULL;
	}
	else
	{
		redir = ft_arr_resize(tokens, size - 2, size, data);
		node = redir_constr(data, redir);
		rest = ft_arr_resize(tokens, 0, size - 2, data);
		node->left = redirections(rest, node->left, data);
	}
	return (node);
}

static t_tree	*pipeline(char **tokens, t_tree *node, t_data *data, int flag)
{
	t_pars	pars;

	pars.ntkns = ft_arrlen(tokens);
	peek_regressive(tokens, &pars, pars.ntkns - 1);
	if (pars.tok.type != PIPE)
	{
		node = construct_tree(tokens, node, data);
		return (node);
	}
	if (flag == START_PIPELINE)
		node = pipe_constr(data, count_pipes(tokens, pars.ntkns - 1));
	else
		node = pipe_constr(data, 0);
	pars.block_r = ft_arr_resize(tokens, pars.tok.pos + 1, pars.ntkns, data);
	node->right = construct_tree(pars.block_r, node->right, data);
	pars.block_l = ft_arr_resize(tokens, 0, pars.tok.pos, data);
	node->left = pipeline(pars.block_l, node->left, data, IN_PIPELINE);
	return (node);
}

static t_tree	*logics(char **tokens, t_tree *node, t_data *data, t_pars pars)
{
	int	pos;

	pos = pars.tok.pos;
	if (pars.tok.type == LOG_OR)
		node = or_constr(data);
	else if (pars.tok.type == LOG_AND)
		node = and_constr(data);
	pars.block_l = ft_arr_resize(tokens, 0, pos, data);
	node->left = construct_tree(pars.block_l, node->left, data);
	pars.block_r = ft_arr_resize(tokens, pos + 1, pars.ntkns, data);
	node->right = construct_tree(pars.block_r, node->right, data);
	return (node);
}

static t_tree	*extract_redir(char **tokens, t_tree *node, t_data *data)
{
	t_pars	pars;
	char	**cmd_tks;

	if (tokens == NULL)
		return (NULL);
	pars.ntkns = ft_arrlen(tokens);
	find_cmd_pos_size(tokens, &pars.cmd);
	peek_regressive(tokens, &pars, pars.ntkns - 1);
	if (pars.cmd.size > 0)
	{
		tokens = rearrange_tokens(data, &tokens);
		find_cmd_pos_size(tokens, &pars.cmd);
		cmd_tks = ft_arr_resize(tokens, pars.cmd.start, pars.ntkns, data);
		node = exec_constr(data, cmd_tks);
		pars.block_l = ft_arr_resize(tokens, 0, pars.cmd.start, data);
		node->left = redirections(pars.block_l, node->left, data);
	}
	else if (pars.cmd.size == 0)
	{
		data->cmd_nbr = -1;
		node = redirections(tokens, node, data);
	}
	return (node);
}

t_tree	*construct_tree(char **tokens, t_tree *node, t_data *data)
{
	t_pars	pars;

	if (tokens == NULL || tokens[0] == NULL)
		return (NULL);
	pars.ntkns = ft_arrlen(tokens);
	peek_regressive(tokens, &pars, pars.ntkns - 1);
	if (pars.tok.type == EXEC)
		node = exec_constr(data, tokens);
	else if ((pars.tok.type == REDIR || pars.tok.type == HERE_DOC)
		&& !data->panic)
		node = extract_redir(tokens, node, data);
	else if (pars.tok.type == SUBSHELL)
	{
		node = subshell_constr(data);
		pars.block_l = ft_arr_resize(tokens, 1, pars.ntkns - 1, data);
		node->left = construct_tree(pars.block_l, node->left, data);
	}
	else if (pars.tok.type == PIPE)
		node = pipeline(tokens, node, data, START_PIPELINE);
	else if (pars.tok.type == LOG_OR || pars.tok.type == LOG_AND)
		node = logics(tokens, node, data, pars);
	return (node);
}
