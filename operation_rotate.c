/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operation_rotate.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:49:50 by youdih            #+#    #+#             */
/*   Updated: 2026/11/30 21:20:18 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	rotate(t_node **stack)
{
	t_node	*last;
	if (!stack || !*stack)
		return (0);
	last = *stack;
	if (!last)
		return (0);
	*stack = last->prev;
	return (1);
}

void	rotate_a(t_state *state)
{
	if (rotate(&state->stack_a))
		register_operation(state, RA);
}

void	rotate_b(t_state *state)
{
	if (rotate(&state->stack_b))
		register_operation(state, RB);
}

void	rotate_both(t_state *state)
{
	rotate(&state->stack_a);
	rotate(&state->stack_b);
	register_operation(state, RR);
}
