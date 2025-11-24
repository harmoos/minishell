/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 19:29:21 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/11 21:03:47 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

char	*take_path(t_data *data, char *str)
{
	t_env	*cur;
	char	*path;
	int		slen;

	if (!data->env_cp || data->env_cp == NULL)
		return (NULL);
	cur = data->env_cp;
	slen = ft_strlen(str);
	while (cur != NULL)
	{
		if (ft_strncmp(cur->line, str, slen) == 0)
		{
			path = malloc(sizeof(char) * (ft_strlen(cur->line) + 2));
			if (!path)
				panic_exit(data, errno);
			ft_strlcpy(path, cur->line + slen, ft_strlen(cur->line) - slen + 1);
		}
		cur = cur->next;
	}
	if (!path)
		return (NULL);
	return (path);
}

static void	cd_second_condition(t_data *data, char *old_pwd, char *arg)
{
	if (chdir(arg) != 0)
	{
		free(old_pwd);
		old_pwd = NULL;
		err_message("minishell: cd: ");
		err_message(arg);
		err_message(": No such file or directory\n");
		data->ex_stat = 1;
	}
	else
	{
		update_pwd(data, old_pwd);
		data->ex_stat = 0;
	}
}

static void	cd_first_condition(t_data *data, char *old_pwd)
{
	char	*path;

	path = take_path(data, "HOME=");
	if (chdir(path) != 0)
	{
		free(old_pwd);
		old_pwd = NULL;
		err_message("minishell: cd: HOME not set\n");
		data->ex_stat = 1;
	}
	else
	{
		update_pwd(data, old_pwd);
		data->ex_stat = 0;
	}
	free(path);
	path = NULL;
}

static void	cd_check_if_null(t_data *data, char *arg, char *old_pwd)
{
	if ((arg == NULL || arg[0] == '\0') && !find_in_env(data, "HOME"))
	{
		err_message("minishell: cd: HOME not set\n");
		data->ex_stat = 1;
		return ;
	}
	old_pwd = get_pwd(data);
	if (!old_pwd)
		return ;
	if ((arg == NULL || arg[0] == '\0') && find_in_env(data, "HOME"))
	{
		cd_first_condition(data, old_pwd);
		return ;
	}
}

void	cd(t_data *data, char **args)
{
	char	*old_pwd;

	if (ft_arrlen(args) > 2)
	{
		err_message("minishell: cd: too many arguments\n");
		data->ex_stat = 1;
		return ;
	}
	if (args[1] && args[1][0] != '\0')
	{
		old_pwd = just_get_pwd(data);
		if (old_pwd == NULL)
			return ;
		cd_second_condition(data, old_pwd, args[1]);
		return ;
	}
	else
	{
		old_pwd = just_get_pwd(data);
		if (old_pwd == NULL)
			return ;
		cd_check_if_null(data, args[1], old_pwd);
	}
	free(old_pwd);
}
