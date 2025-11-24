/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 02:43:58 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 00:03:15 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "minishell.h"
# include "structs.h"

/*		cd.c		*/
char	*take_path(struct s_data *data, char *str);
void	cd(struct s_data *data, char **args);

/*		cd_utils.c		*/
void	update_old_pwd(t_data *data, char *pwd);
void	update_pwd(t_data *data, char *pwd);
char	*get_pwd(t_data *data);

/*		char_gestion		*/
int		is_char(char c, char d, int flag);
int		parse_quotes(char *str);

/*		echo.c		*/
void	echo(struct s_data *data, char **args);

/*		echo_utils.c		*/
int		echo_is_null(char *str);
void	print_echo(t_data *data, char *str);

/*		env.c		*/
void	get_env_tab(struct s_data *data);
int		cp_env(char **env, struct s_data *data);
void	get_env(struct s_data *data, char **args);

/*		export.c		*/
int		find_in_env(struct s_data *data, char *str);
void	export(struct s_data *data, char **args);

/*		export_parsing.c		*/
char	**load_exp_parsing(struct s_data *data, char *str);
int		check_chars(char *str);

/*		export_utils_parsing.c		*/
char	**ft_split_exp(t_data *data, char *str);

/*		pwd.c		*/
void	pwd(t_data *data);
char	*just_get_pwd(t_data *data);

/*		load_parsing.c		*/
int		load_parsing(struct s_data *data);

/*		pre_parsing.c		*/
char	*cpy_str_spaces(t_data *data, char *str, int len);

/*		split_parsing.c		*/
int		count_char(char *str, char c, int i);
char	**ft_split_quotes(t_data *data, char *str);

/*		unset.c		*/
void	unset(struct s_data *data, char **args);

/*		utils_parsing		*/
int		find_char(char *str, char c, int i);
int		check_word(char *str, int i, int len);
char	*check_spaces(t_data *data, char *str);

/*		exit.c		*/
void	exit_close(struct s_data *data, char **args, bool ex_fun, bool child);
void	free_parsing(struct s_data *data);

#endif
