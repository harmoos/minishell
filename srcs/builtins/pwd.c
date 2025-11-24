/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 02:46:51 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 00:45:02 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "utils.h"

int	find_in_env(t_data *data, char *str)
{
	t_env	*cur;

	if (!data->env_cp || data->env_cp == NULL)
		return (0);
	cur = data->env_cp;
	while (cur != NULL)
	{
		if (ft_strncmp(cur->line, str, ft_strlen(str)) == 0)
			return (1);
		cur = cur->next;
	}
	return (0);
}

void	pwd(t_data *data)
{
	char	*pwd;

	pwd = (char *)malloc(sizeof(char) * 700);
	if (!pwd)
		panic_exit(data, errno);
	if (!getcwd(pwd, sizeof(char) * 700))
	{
		free(pwd);
		pwd = NULL;
		err_message("minishell: error retrieving current directory:");
		err_message(" getcwd: cannot access parent directories: ");
		err_message("No such file or directory\n");
		return ;
	}
	printf("%s\n", pwd);
	free(pwd);
	pwd = NULL;
	data->ex_stat = 0;
}
