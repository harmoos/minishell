/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 01:24:00 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/14 04:51:22 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "exec.h"
#include "utils.h"
#include "signals.h"
#include "builtins.h"

void	fill_tmpfile(t_data *data, unsigned char buff[])
{
	int		i;
	int		j;

	data->tmp_file[0] = '.';
	i = 1;
	while (i < TMP_NAME_LEN)
	{
		data->tmp_file[i] = CHARSET[buff[i] % (CHARSET_LEN)];
		i++;
	}
	j = 0;
	while (i + j < TMP_NAME_LEN + TMP_EXT_LEN)
	{
		data->tmp_file[i + j] = TMP_EXT[j];
		j++;
	}
	data->tmp_file[i + j] = '\0';
}

int	check_for_signs(char *line, int i)
{
	int	j;

	j = i;
	if (line[j] == '\'' || line[j] == '\"')
		return (-1);
	if (line[j] >= '0' && line[j] <= '9')
		return (2);
	while ((line[j] >= 'A' && line[j] <= 'Z')
		|| (line[j] >= 'a' && line[j] <= 'z'))
		j++;
	return (j);
}

void	sup_word(t_data *data, char **line, int i)
{
	int		j;
	int		t_len;
	char	*res;

	i++;
	j = i;
	j = check_for_signs(*line, j);
	if (j < 0)
		return ;
	t_len = (int)ft_strlen(*line) - (j - i) + 1;
	res = (char *)malloc(sizeof(char) * t_len);
	if (!res)
		panic_exit(data, errno);
	ft_strlcpy(res, *line, i);
	ft_strlcat(res, *line + j, t_len);
	if ((*line)[j] == '\0')
		ft_strlcat(res, "\n", t_len);
	free(*line);
	*line = ft_strdup(res);
	free(res);
}
