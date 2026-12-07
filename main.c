/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 16:47:45 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 17:26:51 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	create_programmers(int number_of_coders, t_meta *alldata)
{
	int			i;

	alldata->pm = malloc(sizeof(t_prog_meta) * number_of_coders);
	if (!alldata->pm)
		return (1);
	i = 0;
	while (i < number_of_coders)
	{
		(alldata->pm)[i].id = i;
		(alldata->pm)[i].last_compile_time = 0;
		(alldata->pm)[i].priority = 0;
		(alldata->pm)[i].compiles_done = 0;
		pthread_mutex_init(&(alldata->pm)[i].state_lock, NULL);
		(alldata->pm)[i].all_data = alldata;
		pthread_create(&((alldata->pm)[i].prog),
			NULL, programmer, (void *)(&alldata->pm[i]));
		i++;
	}
	return (0);
}

void	free_all(t_meta *all_data, t_heap_ds *heap)
{
	int	i;

	i = 0;
	while (i < all_data->all_args.number_of_coders)
	{
		pthread_mutex_destroy(&all_data->dongles[i]);
		pthread_mutex_destroy(&all_data->pm[i].state_lock);
		i++;
	}
	pthread_mutex_destroy(&all_data->stop_lock);
	pthread_mutex_destroy(&heap->key);
	pthread_cond_destroy(&heap->queue);
	free(all_data->unavailable_dongles);
	free(all_data->pm);
	free(heap->programmers);
	free(heap);
	free(all_data->cooldown_until);
	free(all_data->dongles);
}

int	main(int argc, char **argv)
{
	int				i;
	t_meta			all_data;
	t_args			arguments;
	t_heap_ds		*heap;

	if (parse(argc, argv, &arguments) == 0)
		return (1);
	heap = init_all(&all_data, arguments);
	if (!heap || !all_data.dongles || !all_data.unavailable_dongles
		|| !all_data.cooldown_until)
		return (1);
	gettimeofday(&all_data.start, NULL);
	if (create_programmers(arguments.number_of_coders, &all_data) == 1)
		return (1);
	pthread_create(&all_data.monitoring,
		NULL, monitor, (void *)(&all_data));
	pthread_join(all_data.monitoring, NULL);
	i = 0;
	while (i < all_data.all_args.number_of_coders)
	{
		pthread_join(all_data.pm[i].prog, NULL);
		i++;
	}
	free_all(&all_data, heap);
	return (0);
}
