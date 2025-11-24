/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 19:11:44 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 01:57:28 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define COLOR_CYAN "\1\x1b[36m\2"
# define COLOR_RED "\1\x1b[31m\2"
# define COLOR_GREEN "\1\x1b[92m\2"
# define COLOR_RESET "\1\x1b[0m\2"
# define PROMPT "minishell$ "
# define MATCH 0
# define IN_PIPELINE 1

# include <stdio.h>
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <sys/ioctl.h>
# include <sys/stat.h>
# include <termios.h>
# include <unistd.h>

# include "../libft/libft.h"

#endif
