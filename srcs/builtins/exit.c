/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 03:24:55 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/11 13:14:56 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static int	exit_max_nbr(char *str)
{
	int			diff_len;
	const char	*lim_min;
	const char	*lim_max;

	lim_min = "-9223372036854775809";
	lim_max = "9223372036854775808";
	if (str[0] == '-')
	{
		diff_len = ft_strlen(str) > ft_strlen(lim_min);
		if (diff_len > 0)
			return (1);
		else if (diff_len == 0 && (ft_strcmp(str, lim_min) >= 0))
			return (1);
	}
	else
	{
		diff_len = ft_strlen(str) > ft_strlen(lim_max);
		if (diff_len > 0)
			return (1);
		else if (diff_len == 0 && (ft_strcmp(str, lim_max) >= 0))
			return (1);
	}
	return (0);
}

static int	exit_parsing(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			i++;
		else
			return (EXIT_FAILURE);
	}
	if (exit_max_nbr(str))
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

static void	free_in_exit(t_data *data, bool is_child)
{
	free_double_arr(&(data->env_tab));
	free_env_list(&(data->env_cp));
	free_double_arr(&(data->paths));
	free_double_arr(&(data->args));
	free_tree(&(data->root));
	rl_clear_history();
	if (is_child && data->pids)
		free(data->pids);
	if (data->mem_list)
		free_mem_list(&(data->mem_list));
}

void	exit_close(t_data *data, char **args, bool exit_fun, bool is_child)
{
	if (exit_fun == true)
		printf("exit\n");
	if (args && args[1] && exit_parsing(args[1]))
	{
		err_message("minishell: exit: ");
		err_message(args[1]);
		err_message(": numeric argument required\n");
		data->ex_stat = 2;
	}
	else if (args && args[1])
	{
		if (ft_arrlen(args) > 2)
		{
			data->ex_stat = 1;
			err_message("minishell: exit: too many arguments\n");
			return ;
		}
		data->ex_stat = ft_atoi(args[1]);
	}
	free_in_exit(data, is_child);
	exit(data->ex_stat);
}
