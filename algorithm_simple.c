/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_simple.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 02:20:30 by youdih            #+#    #+#             */
/*   Updated: 2026/12/03 02:20:39 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	max(size_t x, size_t y)
{
	if (x > y)
		return (x);
	return (y);
}

static void	initializing_clock(t_state *state)
{
	size_t	min_distance;
	size_t	max_distance;
	size_t	total_distance;

	min_distance = calculate_distance(state->stack_a, state->size_a, 0);
	max_distance = calculate_distance(state->stack_a, state->size_a, state->size - 1);
	total_distance = max(min_distance, max_distance);
	while (!state->stack_b || state->size_b < 2)
	{
		if (state->stack_a->index == 0 || state->stack_a->index == state->size - 1)
			push_b(state);
		if (total_distance <= state->size / 2)
			rotate_a(state);
		else 
			reverse_rotate_a(state);
	}
	if (state->stack_b->index == state->size - 1)
		rotate_b(state);
}

static int	acceptable_position(t_state *state, t_node *el)
{
	while (state->stack_b->next->index - state->stack_b->index == 1)
		rotate_b(state);
	return (el->index > state->stack_b->index && el->index < state->stack_b->next->index);
}

static size_t	is_rotation_closer(t_state *state)
{
	size_t	i;
	t_node *curr;

	i = 0;
	curr = state->stack_a;
	while (!acceptable_position(state, curr))
	{
		i++;
		curr = curr->prev;
	}
	return (i < state->size_a / 2);
}

void	apply_simple_algorithm(t_state *state)
{
	initializing_clock(state);
	while (state->stack_a)
	{
		if (is_rotation_closer(state))
			while (!acceptable_position(state, state->stack_a))
				rotate_a(state);
		else
			while (!acceptable_position(state, state->stack_a))
				reverse_rotate_a(state);
		push_b(state);
	}
	if (calculate_distance(state->stack_b, state->size_b, state->size - 1) < (state->size / 2))
		while (state->stack_b->index != state->size - 1)
			rotate_b(state);
	else
		while (state->stack_b->index != state->size - 1)
			reverse_rotate_b(state);
	while (state->stack_b)
		push_a(state);
}

