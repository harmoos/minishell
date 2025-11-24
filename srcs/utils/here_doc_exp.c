/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_exp.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 21:10:08 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/14 04:52:43 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

void	re_line(t_data *data, char **line, char *word, int i)
{
	int		j;
	int		t_len;
	char	*res;

	i++;
	j = i;
	j = check_for_signs(*line, j);
	if (j < 0)
		return ;
	t_len = (int)ft_strlen(*line) - (j - i) + (int)ft_strlen(word) + 2;
	res = (char *)malloc(sizeof(char) * t_len);
	if (!res)
		panic_exit(data, errno);
	ft_strlcpy(res, *line, i);
	ft_strlcat(res, word, t_len);
	ft_strlcat(res, *line + j, t_len);
	if ((*line)[j] == '\0')
		ft_strlcat(res, "\n", t_len);
	free(word);
	free(*line);
	*line = ft_strdup(res);
	free(res);
}

char	*create_subword(t_data *data, char *word)
{
	int		w_len;
	char	*res;

	w_len = (int)ft_strlen(word);
	res = (char *)malloc(sizeof(char) * (w_len + 2));
	if (!res)
		panic_exit(data, errno);
	ft_strlcpy(res, word, w_len + 1);
	ft_strlcat(res, "=", w_len + 2);
	free(word);
	word = NULL;
	return (res);
}

char	*get_substr_exp(t_data *data, char *line, int i)
{
	int		j;
	char	*word;
	char	*n_word;

	j = i + 1;
	j = check_for_signs(line, j);
	if (j < 0)
		return (NULL);
	word = ft_substr(line, i + 1, j - i - 1);
	if (!word)
		panic_exit(data, errno);
	n_word = create_subword(data, word);
	if (find_in_env(data, n_word))
		word = take_path(data, n_word);
	else
		word = NULL;
	free(n_word);
	return (word);
}

static void	process_expansion(t_data *data, char **line, int *i, int *sz)
{
	char	*word;

	word = get_substr_exp(data, *line, *i);
	if (word != NULL)
	{
		re_line(data, line, word, *i);
		*i = 0;
	}
	else if ((*line)[*i + 1] != '\'' || (*line)[*i + 1] != '"')
	{
		sup_word(data, line, *i);
		(*i)++;
	}
	*sz = (int)ft_strlen(*line);
}

char	*here_doc_exp(t_data *data, char *line)
{
	int		i;
	int		sz;
	char	*new_line;

	i = 0;
	sz = (int)ft_strlen(line);
	while (i < (sz - 1) && line[i])
	{
		if (line[i] == '$')
		{
			process_expansion(data, &line, &i, &sz);
		}
		else
		{
			i++;
		}
	}
	new_line = ft_strdup(line);
	free(line);
	return (new_line);
}
