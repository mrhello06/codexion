/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:11:35 by anhambar          #+#    #+#             */
/*   Updated: 2026/10/05 19:43:18 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

heap_ds	*create_heap(meta *all_data)
{
	heap_ds	*heap;
	int		capacity;
	
	capacity = all_data->all_args.number_of_coders;
	heap = (heap_ds *)malloc(sizeof(heap_ds));
	heap->capacity = all_data->all_args.number_of_coders;
	heap->programmers = (prog_meta *)malloc(capacity * sizeof(prog_meta));
	heap->size = 0;
	pthread_mutex_init(&heap->key, NULL);
	pthread_cond_init(&heap->queue, NULL);
	all_data->heap = heap;

	return (heap);
}

int	heapify_up(heap_ds *heap, int index)
{
	int	parent_index;
	
	while(index > 0)
	{
		parent_index = parent(index);
		if (heap->programmers[index].priority > heap->programmers[parent_index].priority)
		{
			swap(&heap->programmers[index], &heap->programmers[parent_index]);
			index = parent_index;
		}
		else
			break ;
	}
	return (1);
}

int	heapify_down(heap_ds *heap, int index)
{
	int	left_child_index;
	int	right_child_index;
	int	largest;

	while (left_child(index) < heap->size)
	{
		left_child_index = left_child(index);
		right_child_index = right_child(index);
		largest = index;	
		if (heap->programmers[left_child_index].priority > heap->programmers[largest].priority)
			largest = left_child_index;
		if (right_child_index < heap->size && heap->programmers[right_child_index].priority > heap->programmers[largest].priority)
			largest = right_child_index;
		if (largest != index)
		{
			swap(&heap->programmers[index], &heap->programmers[largest]);
			index = largest;
		}
		else
			break;
	}
	return (1);
}

int	insert(heap_ds *heap, prog_meta el)
{
	if (heap->size >= heap->capacity)
		return (0);
	heap->programmers[heap->size] = el;
	heap->size++;
	heapify_up(heap, heap->size - 1);
	return (1);
}

prog_meta	pop(heap_ds *heap)
{
	prog_meta	poping;
	
	if (heap->size <= 0)
	{
		memset(&poping, 0, sizeof(prog_meta));
		poping.priority = -1;
		return (poping);
	}
	poping = heap->programmers[0];
	heap->programmers[0] = heap->programmers[heap->size - 1];
	heap->size--;
	if (heap->size > 0)
		heapify_down(heap, 0);
	return (poping);
}