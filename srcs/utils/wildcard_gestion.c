/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_gestion.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 21:36:41 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/18 21:39:31 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

int	check_middles(t_data *data, char *new_str, char *entry, int i)
{
	while (entry[data->exp.k_wild])
	{
		if (ft_strncmp(new_str + data->exp.j_wild, entry + data->exp.k_wild,
				i - data->exp.j_wild) == 0)
		{
			data->exp.k_wild += (i - data->exp.j_wild);
			return (1);
		}
		(data->exp.k_wild)++;
	}
	return (0);
}

int	iterate_conditions(t_data *data, char *new_str, char *new_entry)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	k = 0;
	while (new_entry[k])
	{
		i += count_chars(data, new_str, '*', i);
		j = i;
		data->exp.j_wild = j;
		data->exp.k_wild = k;
		while (new_str[i] && new_str[i] != '*')
			i++;
		if (ft_strncmp(new_str + j, new_entry + k, i - j) == 0)
			k += (i - j);
		else if (check_middles(data, new_str, new_entry, i) == 0)
			return (0);
		i += count_chars(data, new_str, '*', i);
		if (new_str[i] == '\0')
			return (1);
	}
	return (0);
}

int	middle_conditions(t_data *data, char *new_str, char *entry)
{
	int		result;
	char	*new_entry;

	new_entry = get_new_entry(data, new_str, entry);
	result = iterate_conditions(data, new_str, new_entry);
	free(new_entry);
	return (result);
}

int	check_last(char *str, char *entry)
{
	int	i;
	int	str_len;
	int	entry_len;
	int	count;

	str_len = ft_strlen(str) - 1;
	entry_len = ft_strlen(entry);
	if (str[str_len] == '*')
		return (1);
	i = str_len;
	while (str[i] && str[i] != '*')
		i--;
	i++;
	count = entry_len - (str_len - i);
	if (ft_strncmp(str + i, entry + count - 1, str_len - i) == 0)
		return (1);
	return (0);
}

int	check_first(char *str, char *entry)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '*')
		i++;
	if (ft_strncmp(str, entry, i) == 0)
		return (i);
	return (-1);
}
