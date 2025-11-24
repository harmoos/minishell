/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 00:24:30 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 00:42:07 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

void	update_old_pwd(t_data *data, char *pwd)
{
	char	*old_pwd;
	char	**exp_arr;

	if (!pwd || pwd == NULL)
		return ;
	old_pwd = malloc(sizeof(char) * (ft_strlen(pwd) + 9));
	if (!old_pwd)
		panic_exit(data, errno);
	ft_strlcpy(old_pwd, "OLDPWD=", 8);
	ft_strlcat(old_pwd, pwd, ft_strlen(pwd) + 9);
	free(pwd);
	pwd = NULL;
	exp_arr = malloc(sizeof(char *) * 3);
	if (!exp_arr)
		panic_exit(data, errno);
	exp_arr[0] = NULL;
	exp_arr[1] = old_pwd;
	exp_arr[2] = NULL;
	export(data, exp_arr);
	free(old_pwd);
	old_pwd = NULL;
	free(exp_arr);
	exp_arr = NULL;
}

void	update_pwd(t_data *data, char *pwd)
{
	char	*a_pwd;
	char	*new_pwd;
	char	**exp_arr;

	update_old_pwd(data, pwd);
	a_pwd = get_pwd(data);
	new_pwd = malloc(sizeof(char) * (ft_strlen(a_pwd) + 6));
	if (!new_pwd)
		panic_exit(data, errno);
	ft_strlcpy(new_pwd, "PWD=", 5);
	ft_strlcat(new_pwd, a_pwd, ft_strlen(a_pwd) + 6);
	free(a_pwd);
	a_pwd = NULL;
	exp_arr = malloc(sizeof(char *) * 3);
	if (!exp_arr)
		panic_exit(data, errno);
	exp_arr[0] = NULL;
	exp_arr[1] = new_pwd;
	exp_arr[2] = NULL;
	export(data, exp_arr);
	free(new_pwd);
	free(exp_arr);
}

char	*just_get_pwd(t_data *data)
{
	char	*pwd;

	pwd = (char *)malloc(sizeof(char) * 700);
	if (!pwd)
		panic_exit(data, errno);
	if (!getcwd(pwd, sizeof(char) * 700))
	{
		if (find_in_env(data, "OLDPWD="))
		{
			free(pwd);
			pwd = take_path(data, "OLDPWD=");
			ft_strlcat(pwd, "/..", ft_strlen(pwd) + 4);
		}
		else
			pwd = NULL;
		return (pwd);
	}
	return (pwd);
}

char	*get_pwd(t_data *data)
{
	char	*pwd;

	pwd = (char *)malloc(sizeof(char) * 700);
	if (!pwd)
		panic_exit(data, errno);
	if (!getcwd(pwd, sizeof(char) * 700))
	{
		if (find_in_env(data, "OLDPWD="))
		{
			free(pwd);
			pwd = take_path(data, "OLDPWD=");
			ft_strlcat(pwd, "/..", ft_strlen(pwd) + 4);
		}
		else
			pwd = NULL;
		err_message("minishell: error retrieving current directory:");
		err_message(" getcwd: cannot access parent directories: ");
		err_message("No such file or directory\n");
		return (pwd);
	}
	return (pwd);
}
