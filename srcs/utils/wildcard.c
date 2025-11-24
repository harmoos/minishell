/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 02:57:29 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/08 01:43:54 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static int	count_size_tab(t_data *data, char *pwd)
{
	int				i;
	DIR				*dir;
	struct dirent	*entry;

	dir = opendir(pwd);
	entry = readdir(dir);
	i = 0;
	if (dir != NULL)
	{
		while (entry)
		{
			if (!count_chars(data, entry->d_name, '.', 0))
				i++;
			entry = readdir(dir);
		}
		if (closedir(dir) != 0)
			return (0);
	}
	return (i);
}

static char	**create_wild_tab(t_data *data, char *pwd)
{
	int		i;
	char	**tab;

	i = count_size_tab(data, pwd);
	tab = (char **)malloc(sizeof(char *) * (i + 1));
	if (!tab)
		panic_exit(data, errno);
	return (tab);
}

static char	**check_one_wildcard(t_data *data, char *pwd)
{
	struct dirent	*entry;
	int				i;
	DIR				*dir;
	char			**tab;

	dir = opendir(pwd);
	entry = readdir(dir);
	tab = create_wild_tab(data, pwd);
	i = 0;
	if (dir != NULL)
	{
		while (entry)
		{
			if (entry->d_name[0] != '.')
			{
				tab[i] = ft_strdup(entry->d_name);
				i++;
			}
			entry = readdir(dir);
		}
		if (closedir(dir) != 0)
			return (NULL);
	}
	tab[i] = NULL;
	return (tab);
}

int	check_wildcard(char *str, char *old_str)
{
	int		i;
	int		str_len;
	int		flag;

	i = 0;
	flag = 0;
	str_len = ft_strlen(str);
	while (i < str_len && str[i])
	{
		if (!is_not_to_exp(old_str))
		{
			if (str[i] == '\'' || str[i] == '\"')
				i = count_char(str, str[i], i);
			if (str[i] == '*')
				flag++;
		}
		i++;
	}
	if (flag)
		return (1);
	return (0);
}

char	**wildcard_init(t_data *data, char *str)
{
	char	*pwd;
	char	**new_args;

	data->exp.str_wild = str;
	pwd = get_pwd(data);
	if (many_chars(str, '*'))
	{
		new_args = check_one_wildcard(data, pwd);
		free(pwd);
		pwd = NULL;
		return (new_args);
	}
	else
	{
		new_args = check_flag_wildcard(data, pwd);
		free(pwd);
		pwd = NULL;
		return (new_args);
	}
	free(pwd);
	pwd = NULL;
	return (NULL);
}
