/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_c.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:59:54 by youdih            #+#    #+#             */
/*   Updated: 2026/12/05 16:02:23 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	clean_stack(t_node **stack, size_t *size)
{
	t_node	*curr;
	t_node	*next;

	curr = *stack;
	while (*size)
	{
	    next = curr->next;
	    free(curr);
	    curr = next;
	    (*size)--;
	}
	*stack = NULL;
}

void	full_clean(t_state *state)
{
	if (state)
	{
		clean_stack(&state->stack_a, &state->size_a);
		clean_stack(&state->stack_b, &state->size_b);
		free(state);
	}
}

void	exit_error(t_state *state)
{
	full_clean(state);
	ft_putstr_fd("Error\n", 2);
	exit(1);
}

static int	has_duplicate(t_node *stack, int value)
{
	t_node	*curr;

	if (!stack)
		return (0);
	if (stack->value == value)
		return (1);
	curr = stack->next;
	while (curr != stack)
	{
		if (curr->value == value)
			return (1);
		curr = curr->next;
	}
	return (0);
}

int	append_stack(t_state *state, int value,
		void (*direction)(t_node **, t_node **))
{
	t_node	*item;

	if (!state || has_duplicate(state->stack_a, value))
		return (0);
	item = malloc(sizeof(t_node));
	if (!item)
		return (0);
	item->value = value;
	item->next = item;
	item->prev = item;
	push(&state->stack_a, &item, direction);
	state->size++;
	state->size_a++;
	update_disorder(state, 0);
	return (1);
}
