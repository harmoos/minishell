/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 02:44:33 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/14 17:47:55 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "structs.h"

# define NULL_BYTE 1

/*		arr_gestion															*/
char	**ft_arrinsert(t_data *data, char **big, char **in, int indx);

/*		array_manipulation.c												*/
int		ft_arrlen(char **arr);
char	*ft_arrtostr(t_data *data, int ac, char **av);
char	**ft_arr_resize(char **arr, int first, int end, t_data *data);

/*		array_manipulation_2.c												*/
char	**ft_arrjoin(char **arr1, char **arr2, t_data *data);

/*		create_tab.c														*/
char	**create_tab(t_data *data, char **args, int i);
char	**final_parsing(t_data *data, char **new_args, char **new_tab);
char	**process_w(t_data *data, char **args, char **new_tab);
char	*check_quotes(t_data *data, char *str);
char	*create_tmp(t_data *data, char *new_arg, int a);

/*		env_utils.c														*/
char	**check_env(t_data *data, char **env);

/*		error_gestion.c														*/
void	err_message(char *str);

/*		exp_exit_stat.c														*/
char	**do_exit_status(t_data *data, char **args);
int		last_check(char *str, char *new_str);
void	check_for_index(t_data *data, char **args);

/*		expand.c															*/
char	*expand(struct s_data *data, char *str, int i);
char	*check_expand(struct s_data *data, char *str);
char	**do_exit_status(t_data *data, char **args);
char	**allocate_new_args(t_data *data, int sz);

/*		expand_gestion.c													*/
int		expand_count(t_data *data, char **args);
char	**allocate_and_expand(t_data *data, char **args, int sz, int count);
char	**expand_gestion(t_data *data, char **args);
char	**cpy_to_arr(t_data *data, char **args);
int		process_quotes(t_data *data, char *str, char *new_str, int i);

/*		expand_manage.c														*/
char	*manage_exp(t_data *data, char *new_str, char *exp, int len);
char	*ft_strcat_char(t_data *data, char *dest, char c);
char	*expand(t_data *data, char *str, int i);
int		print_sign(char *str, int i);

/*		expand_quotes.c														*/
char	*do_expand_quotes(t_data *data, char *new_str, int *i);

/*		expand_utils.c														*/
int		count_expand(t_data *data, char *str);

/*		general_utils.c														*/
void	manage_shlvl(t_data *data);
char	*here_doc_exp(t_data *data, char *line);
void	fill_tmpfile(t_data *data, unsigned char buff[]);
int		check_for_signs(char *line, int i);
void	sup_word(t_data *data, char **line, int i);

/*		linked_list.c														*/
t_list	*lstnew_dblarr(t_data *data, char **content);
t_list	*lstnew_smplarr(t_data *data, char *content);
void	lst_add(t_list **list, t_list *new);

/*		main.c																*/
void	handle_sigint(int sig);

/*		memory.c															*/
void	free_mem_list(t_list **list);
void	free_env_list(t_env **list);
void	free_double_arr(char ***arr);
void	free_tree(t_tree **node);
void	panic_exit(t_data *data, int err);

/*		process_wildcard.c													*/
char	**check_flag_wildcard(t_data *data, char *pwd);
int		count_chars(t_data *data, char *str, char c, int i);

/*		quotes_utils.c														*/
char	*last_sign(t_data *data, char *str, char **new_str, int **i);
char	*get_exp(t_data *data, char **new_str, int **i);

/*		start_parsing.c														*/
char	**start_parsing(t_data *data, char **args);
char	**cpy_to_arr(t_data *data, char **args);
char	**check_for_null(t_data *data, char **args);
char	**expand_expand(t_data *data, char **args);
char	**do_parsing(t_data *data, char **args, char **new_args, int sz);

/*		syntax_error.c														*/
int		check_redir(t_data *data);
int		check_pipes(t_data *data);

/*		wildcard.c															*/
char	**wildcard_init(t_data *data, char *str);
char	*cpy_to_new_str(char *str);
int		many_chars(char *str, char c);
int		check_wildcard(char *str, char *old_str);
int		is_not_to_exp(char *old_str);

/*		wildcard_gestion.c													*/
int		check_middles(t_data *data, char *new_str, char *entry, int i);
int		iterate_conditions(t_data *data, char *new_str, char *new_entry);
int		middle_conditions(t_data *data, char *new_str, char *entry);
int		check_last(char *str, char *entry);
int		check_first(char *str, char *entry);

/*		wildcard_utils.c													*/
char	*get_sub_entry(t_data *data, char **tmp, char *first, char *entry);
char	*get_new_entry(t_data *data, char *str, char *entry);
char	*get_sub_str(char *str);

#endif
