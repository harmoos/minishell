/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 19:38:34 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 02:30:02 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "builtins.h"
#include "utils.h"

static void	change_value(t_data *data, char *str, char *var)
{
	t_env	*cur;

	if (!data->env_cp || data->env_cp == NULL)
		return ;
	cur = data->env_cp;
	while (cur != NULL)
	{
		if (ft_strncmp(cur->line, var, ft_strlen(var)) == 0)
		{
			free(cur->line);
			cur->line = NULL;
			cur->line = ft_strdup(str);
			return ;
		}
		cur = cur->next;
	}
}

static void	add_in_env(t_data *data, char *str)
{
	t_env	*cur;
	t_env	*new_node;

	if (!data->env_cp || data->env_cp == NULL)
		cur = NULL;
	else
		cur = data->env_cp;
	new_node = (t_env *)malloc(sizeof(t_env));
	if (!new_node)
		panic_exit(data, errno);
	new_node->line = ft_strdup(str);
	new_node->next = NULL;
	if (cur == NULL)
		data->env_cp = new_node;
	else
	{
		while (cur->next != NULL)
			cur = cur->next;
		cur->next = new_node;
	}
}

static void	free_export(char **var, char *new)
{
	free(var[0]);
	var[0] = NULL;
	free(var[1]);
	var[1] = NULL;
	free(var);
	var = NULL;
	free(new);
	new = NULL;
}

static char	*create_var(t_data *data, char **args, char **var, int i)
{
	char	*new;
	int		total_len;

	var = load_exp_parsing(data, args[i]);
	if (var == NULL)
		return (NULL);
	total_len = ft_strlen(var[0]) + ft_strlen(var[1]);
	if (var == NULL)
		return (NULL);
	new = (char *)malloc(sizeof(char) * (total_len + 1));
	if (!new)
		panic_exit(data, errno);
	ft_strlcpy(new, var[0], ft_strlen(var[0]) + 1);
	ft_strlcat(new, var[1], total_len + 1);
	free(var[0]);
	var[0] = NULL;
	free(var[1]);
	var[1] = NULL;
	free(var);
	var = NULL;
	return (new);
}

/*
*	export is the main function for the built-in of the export command.
*	It will manage all the necessary functions and work with the string
*	to be exported.
*/

void	export(t_data *data, char **args)
{
	int		i;
	int		found;
	char	*new;
	char	**var;

	found = 0;
	if (!args)
		return ;
	i = 1;
	while (args[i])
	{
		new = create_var(data, args, var, i);
		var = load_exp_parsing(data, new);
		if (var)
		{
			found = find_in_env(data, var[0]);
			if (found)
				change_value(data, new, var[0]);
			else
				add_in_env(data, new);
			free_export(var, new);
		}
		i++;
	}
}
