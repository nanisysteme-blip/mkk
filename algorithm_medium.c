/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_medium.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:38:41 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/05 14:27:15 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	mov_top(t_state *state, size_t distance, size_t index)
{
	if (distance <= state->size_b / 2)
		while (state->stack_b->index != index)
			rotate_b(state);
	else
		while (state->stack_b->index != index)
			reverse_rotate_b(state);
}

void	apply_medium_algorithm(t_state *state)
{
	size_t	rank;
	size_t	range;

	range = squareRoot(state->size);
	while (state->stack_a)
	{
		rank = state->stack_a->index;
		if (rank <= state->size_b)
		{
			push_b(state);
			if (state->size_a > 1 && state->stack_a->index > range + state->size_b)
				rotate_both(state);
			else
				rotate_b(state);
		}
		else if (rank <= range + state->size_b)
			push_b(state);
		else
			rotate_a(state);
	}
	while (state->stack_b)
	{
		mov_top(state, calculate_distance(state->stack_b, state->size_b, state->size_b - 1), state->size_b - 1);
		push_a(state);
	}
}
