/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_tree_1b.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 20:06:23 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/10 13:37:39 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"
#include "exec.h"
#include "builtins.h"

int	check_builtins_fork(char **args, t_data *data)
{
	if (!args[0])
		return (true);
	if (ft_strcmp(args[0], "echo") == MATCH)
		echo(data, args);
	else if (ft_strcmp(args[0], "env") == MATCH)
		get_env(data, args);
	else if (ft_strcmp(args[0], "pwd") == MATCH)
		pwd(data);
	else if (ft_strcmp(args[0], "exit") == MATCH)
		return (true);
	else if (ft_strcmp(args[0], "export") == MATCH)
		export(data, args);
	else if (ft_strcmp(args[0], "unset") == MATCH)
		unset(data, args);
	else if (ft_strcmp(args[0], "cd") == MATCH)
		cd(data, args);
	else
		return (false);
	return (true);
}

int	check_builtins_nofork(t_tree *node, char **args, t_data *data)
{
	if (node->pipeline == IN_PIPELINE)
		return (false);
	if (!args[0])
		return (true);
	if (ft_strcmp(args[0], "exit") == MATCH)
		exit_close(data, args, true, false);
	else if (ft_strcmp(args[0], "export") == MATCH)
		export(data, args);
	else if (ft_strcmp(args[0], "unset") == MATCH)
		unset(data, args);
	else if (ft_strcmp(args[0], "cd") == MATCH)
		cd(data, args);
	else
		return (false);
	return (true);
}
