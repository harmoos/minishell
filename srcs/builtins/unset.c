/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 23:15:50 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 02:16:10 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "builtins.h"
#include "utils.h"

static t_env	*rm_value(t_data *data, t_env *cur, t_env *prev)
{
	t_env	*temp;

	if (!data->env_cp || data->env_cp == NULL)
		return (NULL);
	if (prev == NULL)
	{
		data->env_cp = cur->next;
		free(cur->line);
		cur->line = NULL;
		free(cur);
		cur = NULL;
		cur = data->env_cp;
	}
	else
	{
		prev->next = cur->next;
		temp = cur;
		cur = cur->next;
		free(temp->line);
		temp->line = NULL;
		free(temp);
		temp = NULL;
	}
	return (cur);
}

static void	remove_value(t_data *data, char *str)
{
	t_env	*cur;
	t_env	*prev;
	char	*cmp;

	if (!data->env_cp || data->env_cp == NULL)
		return ;
	cur = data->env_cp;
	prev = NULL;
	cmp = (char *)malloc(sizeof(char) * (ft_strlen(str) + 2));
	if (!cmp)
		panic_exit(data, errno);
	ft_strlcpy(cmp, str, ft_strlen(str) + 1);
	ft_strlcat(cmp, "=", ft_strlen(str) + 2);
	while (cur != NULL)
	{
		if (ft_strncmp(cur->line, cmp, ft_strlen(cmp)) == 0)
			cur = rm_value(data, cur, prev);
		prev = cur;
		if (cur)
			cur = cur->next;
	}
	free(cmp);
	cmp = NULL;
}

void	unset(t_data *data, char **args)
{
	int		i;
	int		found;

	if (!args)
	{
		data->ex_stat = 0;
		return ;
	}
	i = 1;
	while (args[i])
	{
		if (check_chars(args[i]))
		{
			err_message("minishell: unset: `");
			err_message(args[i]);
			err_message("’: not a valid identifier\n");
			return ;
		}
		if (args[i] != NULL)
			found = find_in_env(data, args[i]);
		if (found)
			remove_value(data, args[i]);
		i++;
	}
	data->ex_stat = 0;
}
