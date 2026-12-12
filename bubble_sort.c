/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 08:40:53 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/12 09:04:44 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	swap(int *a)
{
	int c;

	if (!a || !(a + 1))
		return (0);
	c = *a;
	*a = *(a + 1);
	*(a + 1) = c;
	return (1);
}

void	bubble_sort(int *a, int size)
{
	int	end;
	int	last_swap;
	int	i;

	if (size <= 1)
		return ;
	end = size - 1;
	while (end > 0)
	{
		i = 0;
		while (i < end)
		{
			if (a[i] > a[i + 1])
				swap(&a[i]);
			last_swap = i;
			i++;
		}
		end = last_swap;
	}
	return ;
}

int	main(void)
{
	int	flag = 1;
	int	arr[] = {54,98,4,88,8,3,76,2,4,3,0,8,9,6,6,5,1,8,5};
	bubble_sort(arr, 19);
	printf("%d ", arr[0]);
	for (int i = 0;i < 18; i++)
	{
		if (arr[i] > arr[i + 1])
			flag = 0;
		printf("%d ", arr[i + 1]);
	}
	if (flag)
		printf("OK\n");
	else
		printf("KO\n");
	return (0);
}
