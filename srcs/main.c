/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 02:40:56 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/12 02:02:11 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"
#include "build_tree.h"
#include "exec.h"
#include "builtins.h"
#include "signals.h"

static void	clean_nextprompt(t_data *data, int sig)
{
	data->cmd_nbr = 0;
	if (sig != SIGINT || data->panic == true)
		data->panic = false;
	if (sig)
		data->ex_stat = 130;
	free_tree(&(data->root));
	free(data->line);
	data->line = NULL;
	free_double_arr(&(data->env_tab));
	free_double_arr(&(data->paths));
	free_double_arr(&(data->args));
	g_sig_received = 0;
}

void	init_prompt(t_data *data)
{
	get_env_tab(data);
	data->paths = get_path(data);
	data->line = readline(COLOR_CYAN PROMPT COLOR_RESET);
	if (g_sig_received)
		data->ex_stat = 130;
	if (data->line == NULL)
		exit_close(data, data->args, false, false);
	if (data->line && data->line[0])
		add_history(data->line);
	g_sig_received = 0;
}

static void	minishell(t_data *data)
{
	if (!load_parsing(data))
	{
		data->root = construct_tree(data->args, data->root, data);
		if (data->panic)
			return ;
		run_tree(data->root, data);
	}
}

int	main(int ac, char **av, char **env)
{
	t_data							data;

	ft_memset(&data, 0, sizeof(data));
	if (env == NULL || env[0] == NULL)
		env = check_env(&data, env);
	cp_env(env, &data);
	manage_shlvl(&data);
	signal(SIGINT, handle_par_sigint);
	signal(SIGQUIT, SIG_IGN);
	while (ac == 1)
	{
		init_prompt(&data);
		minishell(&data);
		clean_nextprompt(&data, g_sig_received);
	}
	if (ac > 1)
	{
		get_env_tab(&data);
		data.paths = get_path(&data);
		data.line = ft_arrtostr(&data, ac, av);
		minishell(&data);
		exit_close(&data, NULL, false, false);
	}
	return (data.ex_stat);
}
