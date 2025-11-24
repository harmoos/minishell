/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 23:35:33 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/12 00:29:20 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

char	*get_last_cmd(t_data *data)
{
	int		pwd_len;
	char	*pwd;
	char	*res;

	pwd = get_pwd(data);
	if (!pwd)
		return (NULL);
	pwd_len = (int)ft_strlen(pwd);
	res = malloc(sizeof(char) * (pwd_len + 15));
	if (!res)
		panic_exit(data, errno);
	ft_strlcpy(res, "_=", 3);
	ft_strlcat(res, pwd, pwd_len + 4);
	ft_strlcat(res, "/./minishell", pwd_len + 15);
	free(pwd);
	return (res);
}

char	*get_pwd_env(t_data *data)
{
	int		pwd_len;
	char	*pwd;
	char	*res;

	pwd = get_pwd(data);
	if (!pwd)
		return (NULL);
	pwd_len = (int)ft_strlen(pwd);
	res = malloc(sizeof(char) * (pwd_len + 5));
	if (!res)
		panic_exit(data, errno);
	ft_strlcpy(res, "PWD=", 5);
	ft_strlcat(res, pwd, pwd_len + 5);
	free(pwd);
	return (res);
}

char	**check_env(t_data *data, char **env)
{
	char	*pwd;
	char	*cmd;
	char	**new_env;

	if (env == NULL || env[0] == NULL)
	{
		new_env = (char **)malloc(sizeof(char *) * 5);
		if (!new_env)
			panic_exit(data, errno);
		pwd = get_pwd_env(data);
		new_env[0] = ft_strdup(pwd);
		free(pwd);
		new_env[1] = ft_strdup("SHLVL=1");
		new_env[2] = ft_strdup("PATH=/usr/bin");
		cmd = get_last_cmd(data);
		new_env[3] = ft_strdup(cmd);
		free(cmd);
		new_env[4] = NULL;
		return (new_env);
	}
	return (NULL);
}
