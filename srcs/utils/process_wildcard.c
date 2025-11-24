/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_wildcard.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 21:17:13 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 03:20:30 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static int	after_cond(t_data *data, char **new_str, char *str, char *entry)
{
	*new_str = get_sub_str(str);
	if (many_chars(*new_str, '*'))
	{
		free(*new_str);
		return (1);
	}
	if (middle_conditions(data, *new_str, entry) == 0)
	{
		free(*new_str);
		return (0);
	}
	free(*new_str);
	return (-1);
}

static int	apply_conditions(t_data *data, char *str, char *entry)
{
	int		i;
	char	*new_str;

	i = 0;
	if (str[0] != '*')
	{
		i = check_first(str, entry);
		if (i < 0)
			return (0);
	}
	if (many_chars(str + i, '*') == 0)
	{
		if (check_last(str, entry) == 0)
			return (0);
		else
		{
			if (after_cond(data, &new_str, str, entry) == 0)
				return (0);
			else if (after_cond(data, &new_str, str, entry) == 1)
				return (1);
		}
	}
	return (1);
}

static int	count_tab_size_flag(t_data *data, char *str, char *pwd)
{
	struct dirent	*entry;
	int				i;
	int				tmp;
	DIR				*dir;

	dir = opendir(pwd);
	if (dir != NULL)
	{
		entry = readdir(dir);
		i = 0;
		while (entry)
		{
			tmp = apply_conditions(data, str, entry->d_name);
			if (tmp && !many_chars(entry->d_name, '.'))
				i++;
			entry = readdir(dir);
		}
		if (closedir(dir) != 0)
			return (0);
	}
	else
		return (0);
	return (i);
}

char	**read_dir(t_data *data, char ***tab, char *pwd)
{
	struct dirent	*entry;
	int				i;
	DIR				*dir;
	int				tmp;

	i = 0;
	dir = opendir(pwd);
	entry = readdir(dir);
	while (entry)
	{
		tmp = apply_conditions(data, data->exp.str_wild, entry->d_name);
		if (tmp && !many_chars(entry->d_name, '.'))
		{
			(*tab)[i] = ft_strdup(entry->d_name);
			i++;
		}
		entry = readdir(dir);
	}
	if (closedir(dir) != 0)
		return (NULL);
	return (*tab);
}

char	**check_flag_wildcard(t_data *data, char *pwd)
{
	int				i;
	DIR				*dir;
	char			**tab;

	dir = opendir(pwd);
	i = count_tab_size_flag(data, data->exp.str_wild, pwd);
	if (i == 0)
		i++;
	tab = (char **)malloc(sizeof(char *) * (i + 1));
	if (!tab)
		panic_exit(data, errno);
	ft_memset(tab, 0, sizeof(tab) * (i + 1));
	if (dir != NULL)
		tab = read_dir(data, &tab, pwd);
	else
		return (NULL);
	if (tab[0] == NULL)
	{
		tab[0] = ft_strdup(data->exp.str_wild);
		i++;
	}
	closedir(dir);
	return (tab);
}
