/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operation_push.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:32:43 by youdih            #+#    #+#             */
/*   Updated: 2026/12/01 03:13:49 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_next(t_node **dest, t_node **src)
{
	if (!dest || !*dest || !src || !*src)
		return ;
	(*dest)->next->prev = *src;
	(*src)->next = (*dest)->next;
	(*dest)->next = *src;
	(*src)->prev = *dest;
	*dest = *src;
}

void	push_prev(t_node **dest, t_node **src)
{
	if (!dest || !*dest || !src || !*src)
		return ;
	(*src)->next = (*dest)->next;
	(*dest)->next->prev = *src;
	(*dest)->next = *src;
	(*src)->prev = *dest;
}

int	push(t_node **dest, t_node **src,
		void (*direction)(t_node **, t_node **))
{
	t_node	*src_next;
	t_node	*src_prev;
	t_node	*src_tmp;

	if (!dest || !src || !*src)
		return (0) ;
	src_next = (*src)->next;
	src_prev = (*src)->prev;
	src_tmp = *src;
	if (*src != src_next)
	{
		src_next->prev = src_prev;
		src_prev->next = src_next;
		*src = src_prev;
	}
	else
		*src = NULL;
	src_tmp->next = src_tmp;
	src_tmp->prev = src_tmp;
	if (!*dest)
		*dest = src_tmp;
	else
		direction(dest, &src_tmp);
	return (1);
}

void	push_a(t_state *state)
{
	if (!state)
		return ;
	if (push(&state->stack_a, &state->stack_b, push_next))
	{
		register_operation(state, PA);
		state->size_a++;
    		state->size_b--;
	}
}

void	push_b(t_state *state)
{
	if (!state)
		return ;
	if (push(&state->stack_b, &state->stack_a, push_next))
	{
		register_operation(state, PB);
		state->size_b++;
    		state->size_a--;
	}
}
