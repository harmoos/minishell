/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 19:53:09 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/09 00:59:42 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "utils.h"

t_list	*lstnew_dblarr(t_data *data, char **content)
{
	t_list	*new_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		panic_exit(data, errno);
	new_node->content_dbl = content;
	new_node->next = NULL;
	return (new_node);
}

void	lst_add(t_list **list, t_list *new)
{
	t_list	*ptr;

	if (list == NULL || new == NULL)
		return ;
	if (*list == NULL)
		*list = new;
	else
	{
		ptr = *list;
		while (ptr && ptr->next)
			ptr = ptr->next;
		ptr->next = new;
	}
}
