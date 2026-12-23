/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_lists.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:20:09 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/16 13:04:59 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_list	*lstnew_ps(int content)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	node->prev = NULL;
	node->index = -1;
	return (node);
}

t_list	*lstlast_ps(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
		lst = lst->next;
	return (lst);
}

void	lstadd_back_ps(t_all *pswap, t_list *new)
{
	t_list	*end;

	if (!pswap->a.head)
	{
		pswap->a.head = new;
		pswap->a.tail = new;
		pswap->a.size++;
		return ;
	}
	end = lstlast_ps(pswap->a.head);
	end->next = new;
	new->prev = end;
	pswap->a.tail = new;
	pswap->a.size++;
}
