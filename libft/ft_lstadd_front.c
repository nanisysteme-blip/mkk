/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:37:51 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:37:51 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	t_list	*pre_first;

	if (!new || !lst)
		return ;
	pre_first = *lst;
	*lst = new;
	new->next = pre_first;
}
