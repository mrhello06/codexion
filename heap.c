/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:11:35 by anhambar          #+#    #+#             */
/*   Updated: 2026/11/30 18:12:19 by anhambar         ###   ########.fr       */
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
	int	par_pr;
	int	cur_pr;

	while (index > 0)
	{
		parent_index = parent(index);
		cur_pr = heap->programmers[index].priority;
		par_pr = heap->programmers[parent_index].priority;
		if (cur_pr < par_pr)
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
	int	left_i;
	int	right_i;
	int	largest;
	int	l_pr;

	while (left_child(index) < heap->size)
	{
		left_i = left_child(index);
		right_i = right_child(index);
		largest = index;
		l_pr = heap->programmers[largest].priority;
		if (heap->programmers[left_i].priority < l_pr)
			largest = left_i;
		l_pr = heap->programmers[largest].priority;
		if (right_i < heap->size && heap->programmers[right_i].priority < l_pr)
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
