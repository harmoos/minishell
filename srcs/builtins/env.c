/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 02:42:44 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/28 06:04:27 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"

void	get_env_tab(t_data *data)
{
	t_env	*cur;
	int		i;

	i = 0;
	cur = data->env_cp;
	while (cur != NULL)
	{
		i++;
		cur = cur->next;
	}
	data->env_tab = (char **)malloc(sizeof(char *) * (i + 1));
	if (!data->env_tab)
		panic_exit(data, errno);
	cur = data->env_cp;
	i = 0;
	while (cur != NULL)
	{
		data->env_tab[i] = ft_strdup(cur->line);
		cur = cur->next;
		i++;
	}
	data->env_tab[i] = NULL;
}

int	cp_env(char **env, t_data *data)
{
	int		i;
	t_env	*new_node;
	t_env	*prev;

	i = 0;
	prev = NULL;
	while (env[i])
	{
		new_node = (t_env *)malloc(sizeof(t_env));
		if (!new_node)
			panic_exit(data, errno);
		new_node->line = ft_strdup(env[i]);
		new_node->next = NULL;
		if (prev == NULL)
			data->env_cp = new_node;
		else
			prev->next = new_node;
		prev = new_node;
		i++;
	}
	if (prev != NULL)
		prev->next = NULL;
	if (prev)
		return (0);
	return (1);
}

void	get_env(t_data *data, char **args)
{
	t_env	*cur;

	if (ft_arrlen(args) > 1)
	{
		err_message("env: ‘");
		err_message(args[1]);
		err_message("’: No such file or directory\n");
		data->ex_stat = 127;
		return ;
	}
	cur = data->env_cp;
	while (cur != NULL)
	{
		printf("%s\n", cur->line);
		cur = cur->next;
	}
	data->ex_stat = 0;
}
