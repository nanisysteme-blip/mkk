/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:38:18 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:38:21 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static t_list	*make_item(void **content, t_list *first, void (*del)(void *))
{
	t_list	*item;

	item = malloc(sizeof(t_list));
	if (item == NULL)
	{
		ft_lstclear(&first, del);
		del(*content);
		*content = NULL;
		return (NULL);
	}
	item->content = *content;
	item->next = NULL;
	return (item);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*first;
	void	*new_content;
	t_list	*new_item;
	t_list	*pre_result;
	t_list	*current;

	if (!f || !del)
		return (NULL);
	first = NULL;
	new_item = NULL;
	current = lst;
	while (current)
	{
		pre_result = new_item;
		new_content = f(current->content);
		new_item = make_item(&new_content, first, del);
		if (!new_item)
			return (NULL);
		if (first == NULL)
			first = new_item;
		if (pre_result)
			pre_result->next = new_item;
		current = current->next;
	}
	return (first);
}
