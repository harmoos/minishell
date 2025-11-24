/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_helper.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto-  <espinto-@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/03 01:42:35 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/12 01:04:03 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "exec.h"
#include "utils.h"
#include "signals.h"

int	simple_wait(pid_t pid, t_data *data)
{
	int	wstatus;
	int	wait;

	wstatus = 0;
	signal(SIGINT, handle_par_wait);
	wait = waitpid(pid, &wstatus, 0);
	if (wait == -1)
		panic_exit(data, errno);
	if (WIFEXITED(wstatus))
		data->ex_stat = WEXITSTATUS(wstatus);
	else if (WIFSIGNALED(wstatus))
	{
		if (WTERMSIG(wstatus) == SIGQUIT)
		{
			ft_putstr_fd("Quit (core dumped)\n", STDERR_FILENO);
			data->ex_stat = 130;
		}
	}
	signal(SIGINT, handle_par_sigint);
	return (wait);
}

void	wait_processes(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->cmd_nbr)
	{
		if (simple_wait(data->pids[i], data) > 0)
			i++;
	}
}
