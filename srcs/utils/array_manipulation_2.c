/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_manipulation_2.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 20:00:57 by espinto-          #+#    #+#             */
/*   Updated: 2024/12/12 21:22:26 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"

static int	copy_first_arr(t_data *data, char **dest, char **src, int size)
{
	int		i;

	i = 0;
	while (src && src[i] && i < size + 1)
	{
		dest[i] = ft_strdup(src[i]);
		if (dest[i] == NULL)
		{
			free_double_arr(&dest);
			panic_exit(data, errno);
		}
		i++;
	}
	return (i);
}

char	**ft_arrjoin(char **arr1, char **arr2, t_data *data)
{
	char	**new;
	int		size;
	int		i;
	int		j;

	size = ft_arrlen(arr1) + ft_arrlen(arr2);
	new = malloc(sizeof(new) * (size + NULL_BYTE));
	if (new == NULL)
		panic_exit(data, errno);
	i = copy_first_arr(data, new, arr1, size);
	j = 0;
	while (arr2 && arr2[j] && i + j < size + 1)
	{
		new[i + j] = ft_strdup(arr2[j]);
		if (new[i] == NULL)
		{
			free_double_arr(&new);
			panic_exit(data, errno);
		}
	}
	new[i + j] = NULL;
	lst_add(&(data->mem_list), lstnew_dblarr(data, new));
	return (new);
}
