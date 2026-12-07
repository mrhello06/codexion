/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:11:35 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 17:57:44 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

t_heap_ds	*create_heap(t_meta *all_data)
{
	t_heap_ds	*heap;
	int			capacity;

	capacity = all_data->all_args.number_of_coders;
	heap = (t_heap_ds *)malloc(sizeof(t_heap_ds));
	if (!heap)
		return (NULL);
	heap->capacity = all_data->all_args.number_of_coders;
	heap->programmers = (t_prog_meta **)malloc(capacity
			* sizeof(t_prog_meta *));
	if (!heap->programmers)
	{
		free(heap);
		return (NULL);
	}
	heap->size = 0;
	heap->seq = 0;
	pthread_mutex_init(&heap->key, NULL);
	pthread_cond_init(&heap->queue, NULL);
	all_data->heap = heap;
	return (heap);
}

int	heapify_up(t_heap_ds *heap, int index)
{
	int	parent_index;

	while (index > 0)
	{
		parent_index = parent(index);
		if (is_higher(heap->programmers[index],
				heap->programmers[parent_index]))
		{
			swap(&heap->programmers[index],
				&heap->programmers[parent_index]);
			index = parent_index;
		}
		else
			break ;
	}
	return (1);
}

int	heapify_down(t_heap_ds *heap, int index)
{
	int	left_i;
	int	right_i;
	int	largest;

	while (left_child(index) < heap->size)
	{
		left_i = left_child(index);
		right_i = right_child(index);
		largest = index;
		if (is_higher(heap->programmers[left_i], heap->programmers[largest]))
			largest = left_i;
		if (right_i < heap->size && is_higher(heap->programmers[right_i],
				heap->programmers[largest]))
			largest = right_i;
		if (largest != index)
		{
			swap(&heap->programmers[index], &heap->programmers[largest]);
			index = largest;
		}
		else
			break ;
	}
	return (1);
}

int	insert(t_heap_ds *heap, t_prog_meta *el)
{
	if (heap->size >= heap->capacity)
		return (0);
	heap->programmers[heap->size] = el;
	heap->size++;
	heapify_up(heap, heap->size - 1);
	return (1);
}

void	remove_from_heap(t_heap_ds *heap, t_prog_meta *el)
{
	int	i;

	i = 0;
	while (i < heap->size && heap->programmers[i] != el)
		i++;
	if (i >= heap->size)
		return ;
	heap->programmers[i] = heap->programmers[heap->size - 1];
	heap->size--;
	if (i < heap->size)
	{
		heapify_up(heap, i);
		heapify_down(heap, i);
	}
}
