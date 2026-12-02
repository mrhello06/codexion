/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:11:35 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 16:23:16 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

t_heap_ds	*create_heap(t_meta *all_data)
{
	t_heap_ds	*heap;
	int			capacity;

	capacity = all_data->all_args.number_of_coders;
	heap = (t_heap_ds *)malloc(sizeof(t_heap_ds));
	heap->capacity = all_data->all_args.number_of_coders;
	heap->programmers = (t_prog_meta *)malloc(capacity * sizeof(t_prog_meta));
	heap->size = 0;
	pthread_mutex_init(&heap->key, NULL);
	pthread_cond_init(&heap->queue, NULL);
	all_data->heap = heap;
	return (heap);
}

int	heapify_up(t_heap_ds *heap, int index)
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

int	heapify_down(t_heap_ds *heap, int index)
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

int	insert(t_heap_ds *heap, t_prog_meta el)
{
	if (heap->size >= heap->capacity)
		return (0);
	heap->programmers[heap->size] = el;
	heap->size++;
	heapify_up(heap, heap->size - 1);
	return (1);
}

t_prog_meta	pop(t_heap_ds *heap)
{
	t_prog_meta	poping;

	if (heap->size <= 0)
	{
		memset(&poping, 0, sizeof(t_prog_meta));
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
