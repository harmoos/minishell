/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_manipulation.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 02:42:10 by espinto-          #+#    #+#             */
/*   Updated: 2024/12/26 20:29:20 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"

int	ft_arrlen(char **arr)
{
	char	**ptr;

	ptr = arr;
	while (ptr && *ptr)
		ptr++;
	return (ptr - arr);
}

static int	get_total_len(int *ac, char **av)
{
	int	len;
	int	n;

	n = *ac - 1;
	len = 0;
	while (--(*ac) >= 1)
		len += ft_strlen(av[*ac]);
	len += n - 1;
	return (n);
}

char	*ft_arrtostr(t_data *data, int ac, char **av)
{
	char	*str;
	int		len;
	int		i;

	if (ac == 2)
	{
		str = ft_strdup(av[1]);
		if (str == NULL)
			panic_exit(data, errno);
		return (str);
	}
	len = get_total_len(&ac, av);
	str = malloc((len + 1) * sizeof(*str));
	if (str == NULL)
		panic_exit(data, errno);
	i = 0;
	while (av[++ac])
	{
		i += ft_strlcpy(str + i, av[ac], ft_strlen(av[ac]) + 1);
		if (av[ac + 1])
			str[i++] = ' ';
	}
	str[i] = '\0';
	return (str);
}

char	**ft_arr_resize(char **arr, int first, int end, t_data *data)
{
	char	**new;
	int		len;
	int		i;

	if (end - first <= 0)
		return (NULL);
	len = end - first;
	new = malloc(sizeof(*new) * (len + NULL_BYTE));
	if (new == NULL)
		panic_exit(data, errno);
	i = 0;
	while (arr[first + i] && i < len)
	{
		new[i] = ft_strdup(arr[first + i]);
		if (new[i] == NULL)
		{
			free_double_arr(&new);
			panic_exit(data, errno);
		}
		i++;
	}
	new[i] = NULL;
	lst_add(&(data->mem_list), (lstnew_dblarr(data, new)));
	return (new);
}
