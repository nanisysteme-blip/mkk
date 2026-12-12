/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operation_swap.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:31:36 by youdih            #+#    #+#             */
/*   Updated: 2026/11/26 19:56:04 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	swap(t_node **stack)
{
	int	tmp;
	t_node	*head;
	t_node	*head_prev;
	if (!stack || !*stack || (*stack)->value == (*stack)->prev->value)
		return (0);
	head = *stack; 
	head_prev = head->prev;
	tmp = head->value;
	head->value = head_prev->value;
	head_prev->value = tmp;
	return (1);
}

void	swap_a(t_state *state)
{
	if (swap(&state->stack_a))
		register_operation(state, SA);
}

void	swap_b(t_state *state)
{
	if (swap(&state->stack_b))
		register_operation(state, SB);
}

void	swap_both(t_state *state)
{
	int	r1;
	int	r2;

	r1 = swap(&state->stack_a);
	r2 = swap(&state->stack_b);
	if (r1 || r2)
		register_operation(state, SS);
}
