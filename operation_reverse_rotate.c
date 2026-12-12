/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operation_reverse_rotate.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 22:45:57 by youdih            #+#    #+#             */
/*   Updated: 2026/11/26 19:56:12 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h" 

static int	reverse_rotate(t_node **stack)
{
	t_node	*first;
	if (!stack || !*stack)
		return (0);
	first = (*stack)->next;
	if (!first)
		return (0);
	*stack = first;
	return (1);
}

void	reverse_rotate_a(t_state *state)
{
	if (reverse_rotate(&state->stack_a))
		register_operation(state, RRA);
}

void	reverse_rotate_b(t_state *state)
{
	if (reverse_rotate(&state->stack_b))
		register_operation(state, RRB);
}

void	reverse_rotate_both(t_state *state)
{
	int	r1;
	int	r2;

	r1 = reverse_rotate(&state->stack_a);
	r2 = reverse_rotate(&state->stack_b);
	if (r1 || r2)
		register_operation(state, RRR);
}
