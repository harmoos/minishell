/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 22:27:02 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/18 21:38:12 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

int	count_chars(t_data *data, char *str, char c, int i)
{
	int	k;

	(void)data;
	if (!str)
		return (-1);
	k = 0;
	while (str[i] == c)
	{
		i++;
		k++;
	}
	return (k);
}

char	*get_sub_entry(t_data *data, char **tmp, char *first, char *entry)
{
	int		first_len;
	int		secn_len;
	char	*str;

	str = data->exp.str_wild;
	first_len = ft_strlen(entry) - (ft_strlen(str) - data->exp.a_indx) + 1;
	secn_len = ft_strlen(first) - (ft_strlen(str) - data->exp.a_indx) + 1;
	if (first == NULL)
		*tmp = ft_substr(entry, 0, first_len);
	else
		*tmp = ft_substr(first, 0, secn_len);
	return (*tmp);
}

char	*get_new_entry(t_data *data, char *str, char *entry)
{
	int		i;
	int		a;
	char	*entry_dup;
	char	*first_entry;
	char	*tmp_entry;

	i = 0;
	entry_dup = ft_strdup(entry);
	first_entry = NULL;
	while (str[i] != '*')
		i++;
	data->exp.a_indx = i;
	a = data->exp.a_indx;
	i = ft_strlen(str);
	while (str[i] != '*')
		i--;
	if (str[0] != '*')
		first_entry = ft_substr(entry_dup, a, ft_strlen(entry_dup) - a);
	a = ft_strlen(str) - 1;
	while (str[a] != '*')
		a--;
	tmp_entry = get_sub_entry(data, &tmp_entry, first_entry, entry_dup);
	free(entry_dup);
	free(first_entry);
	return (tmp_entry);
}

char	*get_sub_str(char *str)
{
	int		i;
	int		j;
	char	*new_str;

	i = 0;
	while (str[i] != '*')
		i++;
	j = i;
	i = ft_strlen(str);
	while (str[i] != '*')
		i--;
	new_str = ft_substr(str, j, i - j + 1);
	return (new_str);
}
