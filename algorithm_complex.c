/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_complex.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 03:16:37 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/03 02:20:24 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


// current logic:
// for xx? (xx0, xx1 .. xx9) there is 50 variants 
// so for each variants_size (50) we do variant_size pushes + (stack_size - variant_size rotations)
// xx0 : 50 pushes + 450 rotations
// xx1 : 50 pushes + 400 rotations
// xx2 : 50 pushes + 350 rotations
// xx3 : 50 pushes + 300 rotations
// xx4 : 50 pushes + 250 rotations
// xx5 : 50 pushes + 200 rotations
// xx6 : 50 pushes + 150 rotations
// xx7 : 50 pushes + 100 rotations
// xx8 : 50 pushes + 50 rotations
// xx9 : 50 pushes + 0 rotations
// the sum :
// 50 * 10 pushes = 500 | (i=1|10)SIGMA 500 - 50*i = 2250
// 2750
// so for the current logic applied to 500 sized list 0-499
// mod = 1 : 2750
// mod = 10 : 2750
// mod = 100 : 500 pushes + (i=1|5)SIGMA 500 - 100*i = 1000 = 1500
// TOTAL: 2750 * 2 + 1500 = 7000
// additional rotations 500 * 3 after each mod the result is pushed back to stack_a
// TOTAL: 8500
//
// OPTIMIZATION #1
// -> the idea is to remove the need to push to stack_a after each mod
// after mod = 1 (stack_b) 0 at the bottom
// after mod = 10 (stack_a) 0 at the bottom
// after mod = 100 (stack_b) 0 at the bottom
// ends thus it need the result back at stack_a so move it to stack_a + 500 (0 at the top)
// TOTAL: 7000 + 500 = 7500
//
// OPTIMIZATION #2
// -> the idea is to apply this special sorting done to one mod, but it will disorder the next mod
// for example at mod = 1
// we will pull 2 numbers at a time, (4,5) then (3,6) then (2,7) then (1,8) then (0,9)
// if its the lowest of those 2 numbers we push it and rotate other wise if its the bigest we push only
// [xx4][xx5][head]
// [xx3][xx4][xx5][xx6][head]
// ...
// [xx0][xx1][xx2][xx3][xx4][xx5][xx6][xx7][xx8][xx9][head]
// the cost of this:
// 100 pushes + 400 rotations + 50 rotations (for the min numbers) = 550
// 100 pushes + 300 rotations + 50 rotations (for the min numbers) = 450
// 100 pushes + 200 rotations + 50 rotations (for the min numbers) = 350
// 100 pushes + 100 rotations + 50 rotations (for the min numbers) = 250
// 100 pushes + 0 rotations + 50 rotations (for the min numbers) = 150
// (i=1|5) SIGMA 650 - 100*i;
// TOTAL is: 1750 (1000 less then the normal k = [0,9] approach)
// so the idea is to have group of 2 numbers at each iteration (x,y)
// x = [4,0], i = [0,4] | x = f(i) = 4 - i;
// y = [5,9], i = [0,4] | y = f(i) = 5 + i;
// (will end with stack_b 0 at the bottom)
// why this fails at mod = 10
//
// we have stack_b [xx0][xx1][xx2][xx3][xx4][xx5][xx6][xx7][xx8][xx9][head]
// so lets try the same method on stack_b -> stack_a and lets assume it will always find lowest before the highest x before y (doesnt really matter tho)
// 4,5
// [x49][x59][head]
// [x48][x49][x59][x58][head]
// see it's already wrong, its mirrored at xx? it should be
// [x48][x49][x58][x59][head]
// however x?x is sorted but that doesn't matter before we missed up what mod = 1 established so its only valid for mod = 1
// TOTAL is : 1750 + 2750 + 1500 = 6000 + 500 = 6500
// 
// different approach to 0..9 selection
//
//

int	get_max_digit(t_node *stack, size_t size, int mod)
{
	size_t	i;
	int	digit;
	int	max;

	i = 0;
	max = 0;
	while (i < size)
	{
		digit = (stack->index / mod) % 10;
		if (digit > max)
			max = digit;
		stack = stack->prev;
		i++;
	}
	return (max);
}

void	special_case(t_state *state, size_t mod)
{
	size_t	k;
	size_t	n;
	size_t	count;

	k = 0;
	while (k < 5)
	{
		count = 0;
		n = state->size_a;
		while (count < n)
		{
			if ((state->stack_a->index / mod) % 10 == 5 + k)
				push_b(state);
			else if ((state->stack_a->index / mod) % 10 == 4 - k)
			{
				push_b(state);
				if (state->size_a && ((state->stack_a->index / mod) % 10 == 4 - k || (state->stack_a->index / mod) % 10 == 5 + k))
					rotate_b(state);
				else
				{
					rotate_both(state);
					count++;
				}
			}
			else
				rotate_a(state);
			count++;
		}
		k++;
	}
}

void	default_case(t_state *state, size_t mod, int max_digit)
{
	size_t	k;
	size_t	n;
	size_t	count;

	k = 0;
	while (k <= (size_t)max_digit)
	{
		count = 0;
		n = state->size_a;
		while (count < n)
		{
			if ((state->stack_a->index / mod) % 10 == k)
				push_b(state);
			else
				rotate_a(state);
			count++;
		}
		k++;
	}
}

void	reverse_default_case(t_state *state, size_t mod, int max_digit)
{
	int	k;
	size_t	n;
	size_t	count;

	k = max_digit;
	while (k >= 0)
	{
		count = 0;
		n = state->size_b;
		while (count < n)
		{
			if ((state->stack_b->index / mod) % 10 == (size_t)k)
				push_a(state);
			else
				rotate_b(state);
			count++;
		}
		k--;
	}
}

void	minimized_case(t_state *state, size_t mod, int max_digit)
{
	size_t	i;
	size_t	n;
	int	k;
	size_t	push_count;

	i = 0;
	n = state->size_b;
	push_count = 0;
	// pushe [5, 9] to stack_a
	while (i < n)
	{
		if ((state->stack_b->index / mod) % 10 > (size_t)max_digit / 2)
			push_a(state);
		else
			rotate_b(state);
		i++;
	}
	k = (max_digit / 2) + 1;
	push_count += state->size_b;
	// startig from 5 to 9 push by order to stack_b
	while (k < max_digit)
	{
		i = 0;
		n = state->size_a;
		while (i < n)
		{
			if ((state->stack_a->index / mod) % 10 == (size_t)k)
				push_b(state);
			else
				rotate_a(state);
			i++;
		}
		k++;
	}
	push_count = state->size_b - push_count;
	// restore everything back
	// now stack a has 5-9
	while (push_count--)
		push_a(state);
	// push from  4 to 0 back to stack a
	k = max_digit / 2;
	while ((state->size >= mod * 10 && k >= 0) || (state->size < mod * 10 && k > 0))
	{
		i = 0;
		n = state->size_b;
		while (i < n)
		{
			if ((state->stack_b->index / mod) % 10 == (size_t)k)
				push_a(state);
			else
				rotate_b(state);
			i++;
		}
		k--;
	}
}

void	reverse_minimized_case(t_state *state, size_t mod, int max_digit)
{
	size_t	i;
	size_t	n;
	int	k;
	size_t	push_count;

	i = 0;
	n = state->size_a;
	// pushe [0,1] to stack_a
	while (i < n)
	{
		if ((state->stack_a->index / mod) % 10 < (size_t)max_digit / 2)
			push_b(state);
		else
			rotate_a(state);
		i++;
	}
	k = max_digit / 2;
	push_count = state->size_a;
	// startig from [1] push by order to stack_b
	while (k > 1)
	{
		k--;
		i = 0;
		n = state->size_b;
		while (i < n)
		{
			if ((state->stack_b->index / mod) % 10 == (size_t)k)
				push_a(state);
			else
				rotate_b(state);
			i++;
		}
	}
	push_count = state->size_a - push_count;
	// restore everything back
	// now stack b has 0-1<-head
	while (push_count--)
		push_b(state);
	// push from 2 3 4 back to stack b
	k = max_digit / 2;
	while ((state->size >= mod * 10 && k <= max_digit) || (state->size < mod * 10 && k < max_digit))
	{
		i = 0;
		n = state->size_a;
		while (i < n)
		{
			if ((state->stack_a->index / mod) % 10 == (size_t)k)
				push_b(state);
			else
				rotate_a(state);
			i++;
		}
		k++;
	}
}
void	apply_complex_algorithm(t_state *state)
{
	size_t	mod;
	int	deflt;
	int	max;

	mod = 1;
	deflt = 1;
	while (state->size > mod)
	{
		if (mod == 1)
			special_case(state, mod);
		else if (deflt)
		{
			max = get_max_digit(state->stack_a, state->size_a, mod);
			// if (max > 4)
				reverse_minimized_case(state, mod, max);
			// else
			// 	default_case(state, mod, max);
		}
		else
		{
			max = get_max_digit(state->stack_b, state->size_b, mod);
			// if (max > 4)
				minimized_case(state, mod, max);
			// else
			// 	reverse_default_case(state, mod, max);
		}
		mod *= 10;
		deflt ^= 1;
	}
	while (state->size_b)
		push_a(state);
	printf("finalizing; -----------------------------\n");
	t_node *curr = state->stack_a;
	size_t n = 0;
	while (n < state->size_a)
	{
		printf("i: %0.3zu\n", curr->index);
		curr = curr->prev;
		n++;
	}
}
