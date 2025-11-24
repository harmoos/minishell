/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_manage.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 00:07:39 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 03:29:47 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

char	*manage_exp(t_data *data, char *new_str, char *exp, int len)
{
	char	*new;
	int		i;

	i = 1;
	new = (char *)malloc(sizeof(char) * (len + 1));
	if (!new)
		panic_exit(data, errno);
	if (many_chars(new_str, '$'))
	{
		i = count_char(new_str, new_str[i], i);
		new = ft_substr(new_str, 1, i);
		return (new);
	}
	if (new_str)
	{
		ft_strlcpy(new, new_str, ft_strlen(new_str) + 1);
		ft_strlcat(new, exp, len + 1);
	}
	else
		ft_strlcpy(new, exp, ft_strlen(exp) + 1);
	free(new_str);
	new_str = NULL;
	return (new);
}

char	*ft_strcat_char(t_data *data, char *dest, char c)
{
	int		dest_len;
	char	*new;

	if (!c)
		return (dest);
	if (dest != NULL)
		dest_len = ft_strlen(dest);
	else
		dest_len = 0;
	new = (char *)malloc(sizeof(char) * (dest_len + 2));
	if (!new)
		panic_exit(data, errno);
	memset(new, 0, dest_len + 2);
	if (dest_len > 0)
		ft_strlcpy(new, dest, dest_len + 1);
	new[dest_len] = c;
	dest_len++;
	new[dest_len] = '\0';
	free(dest);
	return (new);
}

static char	*is_in_env(t_data *data, char *res, char *name)
{
	res = take_path(data, name);
	if (data->exp.no_split == 0)
		data->exp.exp_true = 1;
	else
		data->exp.exp_true = 0;
	data->exp.no_split = 0;
	return (res);
}

static char	*manage_expand(t_data *data, char *name)
{
	int		i;
	char	*res;

	i = 0;
	while (name[i])
		i++;
	if (name[i - 1] == '\'' || name[i - 1] == '\"')
		i--;
	if (name[i - 1] != '=')
	{
		res = (char *)malloc(sizeof(char) * (i + 2));
		if (!res)
			panic_exit(data, errno);
		ft_strlcpy(res, name, i + 1);
		ft_strlcat(res, "=", i + 2);
		free(name);
		name = NULL;
		name = ft_strdup(res);
		free(res);
		res = NULL;
	}
	if (find_in_env(data, name) == 1)
		res = is_in_env(data, res, name);
	free(name);
	return (res);
}

char	*expand(t_data *data, char *str, int i)
{
	char	*name;
	char	*res;
	int		sz;

	i++;
	sz = i;
	res = NULL;
	while ((str[sz] >= '0' && str[sz] <= '9')
		|| (str[sz] >= 'a' && str[sz] <= 'z')
		|| (str[sz] >= 'A' && str[sz] <= 'Z'))
		sz++;
	if ((sz - i) == 0)
	{
		res = ft_strdup("$");
		return (res);
	}
	name = ft_substr(str, i, sz - i);
	res = manage_expand(data, name);
	return (res);
}
