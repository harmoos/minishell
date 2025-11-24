/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constr_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 18:42:24 by espinto-          #+#    #+#             */
/*   Updated: 2024/12/26 08:49:08 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "build_tree.h"
#include "utils.h"
#include "parsing.h"

int	is_redir(char *token)
{
	if (ft_strcmp(token, "<") == MATCH)
		return (1);
	else if (ft_strcmp(token, ">") == MATCH)
		return (1);
	else if (ft_strcmp(token, "<<") == MATCH)
		return (1);
	else if (ft_strcmp(token, ">>") == MATCH)
		return (1);
	else
		return (0);
}

void	find_cmd_pos_size(char **tokens, t_cmd *cmd)
{
	int	i;

	i = 0;
	while (tokens[i] && is_redir(tokens[i]) == 0)
		i++;
	if (i != 0)
	{
		cmd->start = 0;
		cmd->size = i;
		return ;
	}
	while (tokens[i] && is_redir(tokens[i]))
		i += 2;
	cmd->start = i;
	while (tokens[i] && is_redir(tokens[i]) == 0)
		i++;
	cmd->size = i - cmd->start;
}

static void	copy_cmd(t_data *data, char ***new, char ***tokens, int size)
{
	int	j;
	int	i;

	i = ft_arrlen(*new);
	j = 0;
	while (j < size)
	{
		if ((*tokens)[j] == NULL)
			j++;
		else
		{
			(*new)[i] = ft_strdup((*tokens)[j]);
			if ((*new)[i] == NULL)
				panic_exit(data, errno);
			free((*tokens)[j]);
			(*tokens)[j] = NULL;
			i++;
			j++;
		}
	}
	(*new)[i] = NULL;
}

static void	copy_redir(t_data *data, char ***new, char ***tokens)
{
	int	j;
	int	i;

	i = 0;
	j = 0;
	while ((*tokens)[j])
	{
		if ((*tokens)[j][0] == '<' || (*tokens)[j][0] == '>')
		{
			(*new)[i] = ft_strdup((*tokens)[j]);
			if ((*new)[i] == NULL)
				panic_exit(data, errno);
			free((*tokens)[j]);
			(*tokens)[j] = NULL;
			(*new)[i + 1] = ft_strdup((*tokens)[j + 1]);
			if ((*new)[i + 1] == NULL)
				panic_exit(data, errno);
			free((*tokens)[j + 1]);
			(*tokens)[j + 1] = NULL;
			i = i + 2;
			j = j + 2;
		}
		else
			j++;
	}
}

char	**rearrange_tokens(t_data *data, char ***tokens)
{
	int		size;
	char	**new;

	size = ft_arrlen(*tokens);
	new = malloc(sizeof(new) * (size + 1));
	if (new == NULL)
		panic_exit(data, errno);
	ft_memset(new, 0, sizeof(new) * (size + 1));
	lst_add(&(data->mem_list), (lstnew_dblarr(data, new)));
	copy_redir(data, &new, tokens);
	copy_cmd(data, &new, tokens, size);
	return (new);
}
