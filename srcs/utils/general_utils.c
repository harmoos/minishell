/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 22:02:45 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 03:24:04 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "utils.h"

static int	find_shlvl(t_data *data)
{
	t_env	*cur;
	char	*value;
	int		nb;

	nb = 0;
	if (!data->env_cp || data->env_cp == NULL)
		return (-1);
	cur = data->env_cp;
	while (cur != NULL)
	{
		if (ft_strncmp(cur->line, "SHLVL=", 6) == 0)
		{
			value = ft_strchr(cur->line, '=');
			if (value != NULL)
				nb = ft_atoi(value + 1) + 1;
			return (nb);
		}
		cur = cur->next;
	}
	return (-1);
}

static void	prepare_shlvl(t_data *data, int nb, char ***shlvl)
{
	int		len;
	char	*value;

	value = ft_itoa(nb);
	len = ft_strlen(value);
	(*shlvl)[0] = ft_strdup("export");
	(*shlvl)[1] = (char *)malloc(sizeof(char) * (len + 8));
	if (!(*shlvl)[1])
		panic_exit(data, errno);
	ft_strlcpy((*shlvl)[1], "SHLVL=", 7);
	ft_strlcat((*shlvl)[1], value, len + 8);
	(*shlvl)[2] = NULL;
	free(value);
	value = NULL;
}

void	manage_shlvl(t_data *data)
{
	int		nb;
	char	**shlvl;

	nb = find_shlvl(data);
	shlvl = (char **)malloc(sizeof(char *) * 3);
	if (!shlvl)
		panic_exit(data, errno);
	if (nb > 0)
	{
		prepare_shlvl(data, nb, &shlvl);
		export(data, shlvl);
		free_double_arr(&shlvl);
	}
	else
		free(shlvl);
}
