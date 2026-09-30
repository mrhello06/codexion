/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:11:35 by anhambar          #+#    #+#             */
/*   Updated: 2026/09/30 17:58:56 by anhambar         ###   ########.fr       */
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

	return (heap);
}

int heapify_up(heap_ds *heap, int index)
{
	int	parent_index;
	
	while(index > 0)
	{
		parent_index = parent(index);
		swap(&heap->programmers[index], &heap->programmers[parent_index]);
		index = parent_index;
	}
	return (1);
}

int	insert(heap_ds *heap, prog_meta el)
{
	if (heap->size >= heap->capacity)
		return (0);
	heap->programmers[heap->size] = el;
	heap->size++;

	//HEAPIFY IT
	
	return (1);
}