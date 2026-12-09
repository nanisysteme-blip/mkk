/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 15:41:16 by youdih            #+#    #+#             */
/*   Updated: 2026/12/09 06:01:49 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "libft/libft.h"


typedef enum e_return_type
{
	SUCCESS,
	ERROR,
}	t_return_type;

typedef enum e_strategy
{
	NONE,
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
}	t_strategy;

typedef enum e_operation
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}	t_operation;

typedef struct s_node
{
	int value;
	size_t index;
	struct s_node *next;
	struct s_node *prev;
} t_node;

typedef struct s_state
{
	t_node	*stack_a;
	t_node	*stack_b;
	size_t	size;
	float	disorder;
	t_strategy strategy;
	t_return_type ret;
	int	benchmark;
	unsigned long	operations[11];
	size_t size_a;
	size_t size_b;
} t_state;

int	append_stack(t_state *state, int value, void (*direction)(t_node **, t_node **));
int    push(t_node **dest, t_node **src, void (*direction)(t_node **, t_node **));
void	push_next(t_node **dest, t_node **src);
void	push_prev(t_node **dest, t_node **src);
void	push_a(t_state *state);
void	push_b(t_state *state);
void	swap_a(t_state *state);
void	swap_b(t_state *state);
void	swap_both(t_state *state);
void	rotate_a(t_state *state);
void	rotate_b(t_state *state);
void	rotate_both(t_state *state);
void	reverse_rotate_a(t_state *state);
void	chunk(t_state *state);
void	reverse_rotate_b(t_state *state);
void	reverse_rotate_both(t_state *state);
t_state	*initiate_state(int argc, char **argv);
void	exit_error(t_state *state);
void	update_disorder(t_state *state, int finalize);
void	output_benchmark(t_state *state);
void	register_operation(t_state *state, t_operation op);
void	apply_simple_algorithm(t_state *state);
void	apply_medium_algorithm(t_state *state);
void	apply_complex_algorithm(t_state *state);
int	is_valid_comparison(t_node *s1, t_node *s2);
void	assign_ranks(t_state *state);
int	is_sorted(t_state *state);
int	squareRoot(float n);
void	sort(t_state *state);
int	is_really_sorted(t_state *state);
size_t	calculate_distance(t_node *stack, size_t size, size_t target);
void	full_clean(t_state *state);

#endif
