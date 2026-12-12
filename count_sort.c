/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 11:13:09 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/11 14:51:00 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>

int	range(int *arr, int size, int *min)
{
	int	i;
	int	max;

	i = 0;
	*min = 0;
	while (i < size)
	{
		if (arr[i] > max)
			max = arr[i];
		if (arr[i] < *min)
			*min = arr[i];
		i++;
	}
	return (max - *min + 1);
}

void	count_sort(int *arr, int size)
{
	int r;
	int	min;
	int	output[size];
	int	i;


	min = 0;
	//determinate the range . who is max - min + 1
	r = range(arr, size, &min);
	// create count arry of size range r
	int	count[r];
	memset(count, 0, (r * 4));
	// count occurence of each value on the array arr
	i = 0;
	while (i < size)
	{
		count[arr[i] - min]++;
		i++;
	}
	// compute accumulate sum count array
	i = 1;
	while (i < r)
	{
		count[i] += count[i - 1]; // so the arr[i] value , represente the number of arr value who are  less than or egal to the (i + min) arr value
		i++;
	}
	// builts output array;
	i = size - 1;
	while (i >= 0)
	{
		output[count[arr[i] - min] - 1] = arr[i];
		count[arr[i] - min]--;
		i--;
	}
	while (i < size)
	{
			arr[i] = output[i];
			i++;
	}
	return ;
}

int	main(void)
{
	int	flag = 1;
	int	arr[] = {54,98,4,88,8,3,76,2,4,3,0,8,9,6,6,5,1,8,5};
	count_sort(arr, 19);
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
