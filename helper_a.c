/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_a.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:26:49 by youdih            #+#    #+#             */
/*   Updated: 2026/12/02 04:06:54 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	update_disorder(t_state *state, int finalize)
{
	t_node	*curr;
	t_node	*head;

	if (state->size < 2) 
		return ;
	if (finalize)
	{
		state->disorder = state->disorder / (((state->size*(state->size - 1))/2));
		state->disorder *= 100;
		return ;
	}
	curr = state->stack_a->next;
	head = curr->next;
	while(curr->value != head->value)
	{
		if (curr->value < head->value)
			state->disorder++;
		head = head->next;
	}
}

void	register_operation(t_state *state, t_operation op)
{
	state->operations[op]++;

	// if (op == SA)
	// 	ft_putstr_fd("sa\n", 1);
	// else if (op == SB)
	// 	ft_putstr_fd("sb\n", 1);
	// else if (op == SS)
	// 	ft_putstr_fd("ss\n", 1);
	// else if (op == PA)
	// 	ft_putstr_fd("pa\n", 1);
	// else if (op == PB)
	// 	ft_putstr_fd("pb\n", 1);
	// else if (op == RA)
	// 	ft_putstr_fd("ra\n", 1);
	// else if (op == RB)
	// 	ft_putstr_fd("rb\n", 1);
	// else if (op == RR)
	// 	ft_putstr_fd("rr\n", 1);
	// else if (op == RRA)
	// 	ft_putstr_fd("rra\n", 1);
	// else if (op == RRB)
	// 	ft_putstr_fd("rrb\n", 1);
	// else if (op == RRR)
	// 	ft_putstr_fd("rrr\n", 1);
}

void	assign_ranks(t_state *state)
{
	size_t	i;

	t_node	*curr;
	t_node	*other;

	i = 0;
	curr = state->stack_a;
	while (i < state->size)
	{
		other = curr->prev;
		while (other != curr)
		{
			if (other->value < curr->value)
				curr->index++;
			other = other->prev;
		}
		i++;
		curr = curr->prev;
	}
}

