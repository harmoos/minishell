/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_cmds_access.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 16:29:04 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 21:02:44 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "exec.h"

static bool	addressed_cmd(char *cmd)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '/')
			return (true);
		i++;
	}
	return (false);
}

static void	try_cmd_helper(char *cmd, t_data *data)
{
	struct stat	statbuf;

	if (access(cmd, F_OK) != 0)
	{
		ft_putstr_fd(cmd, STDERR_FILENO);
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
		data->ex_stat = 127;
	}
	else if (stat(cmd, &statbuf) == -1)
		panic_exit(data, errno);
	else if (S_ISDIR(statbuf.st_mode))
	{
		ft_putstr_fd(cmd, STDERR_FILENO);
		ft_putstr_fd(": Is a directory\n", STDERR_FILENO);
		data->ex_stat = 126;
	}
	else if (access(cmd, X_OK) != 0)
	{
		ft_putstr_fd(cmd, STDERR_FILENO);
		ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
		data->ex_stat = 126;
	}
	else
		return ;
	panic_exit(data, data->ex_stat);
}

static void	try_cmd_access(char *cmd, t_data *data)
{
	if (addressed_cmd(cmd))
		try_cmd_helper(cmd, data);
	else
	{
		ft_putstr_fd(cmd, STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		data->ex_stat = 127;
		panic_exit(data, data->ex_stat);
	}
}

static char	*join_pathcmd(char *p, char *cmd)
{
	size_t	len;
	char	*cpath;
	int		i;
	int		j;

	if (p == NULL || cmd == NULL)
		return (NULL);
	len = ft_strlen(p) + ft_strlen(cmd) + SLASH;
	cpath = malloc(sizeof(char) * (len + 1));
	if (cpath == NULL)
		return (NULL);
	i = -1;
	while (p[++i])
		cpath[i] = p[i];
	cpath[i] = '/';
	i++;
	j = -1;
	while (cmd[++j])
	{
		cpath[i] = cmd[j];
		i++;
	}
	cpath[i] = '\0';
	return (cpath);
}

char	*check_cmds_access(char *cmd, t_data *data)
{
	char	*try;
	int		i;
	int		ok;

	ok = 0;
	if (addressed_cmd(cmd))
	{
		try_cmd_access(cmd, data);
		return (cmd);
	}
	i = 0;
	while (data->paths && data->paths[i])
	{
		try = join_pathcmd(data->paths[i], cmd);
		if (try == NULL)
			panic_exit(data, errno);
		i++;
		if (access(try, F_OK | R_OK | X_OK) == 0 && ++ok)
			break ;
		free(try);
	}
	if (!ok && i == ft_arrlen(data->paths))
		try_cmd_access(cmd, data);
	free(cmd);
	return (try);
}
