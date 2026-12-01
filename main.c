/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 16:47:45 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/01 19:16:03 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

pthread_mutex_t	*create_dongles(int number_of_coders)
{
	pthread_mutex_t	*dongles;
	int				i;

	dongles = malloc(sizeof(pthread_mutex_t) * number_of_coders);
	i = 0;
	while (i < number_of_coders)
	{
		pthread_mutex_init(&dongles[i], NULL);
		i++;
	}
	return (dongles);
}

void	create_programmers(int number_of_coders, meta *alldata)
{
	int			i;

	alldata->pm = malloc(sizeof(prog_meta) * number_of_coders);
	if (!alldata->pm)
		return ;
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
}

int	*init_unavailable(int number_of_coders)
{
	int	*arr;
	int	i;

	arr = malloc(sizeof(int) * number_of_coders);
	if (!arr)
		return (NULL);
	i = 0;
	while (i < number_of_coders)
	{
		arr[i] = 1;
		i++;
	}
	return (arr);
}

long	*init_cooldowns(int number_of_coders)
{
	long	*arr;
	int		i;

	arr = malloc(sizeof(long) * number_of_coders);
	if (!arr)
		return (NULL);
	i = 0;
	while (i < number_of_coders)
	{
		arr[i] = 0;
		i++;
	}
	return (arr);
}

int	main(int argc, char **argv)
{
	struct timeval	start;
	int				i;
	pthread_mutex_t	*dongles;
	meta			all_data;
	args			arguments;
	heap_ds			*heap;

	gettimeofday(&start, NULL);
	all_data.start = start;
	if (parse(argc, argv, &arguments) == 0)
		return (0);
	dongles = create_dongles(arguments.number_of_coders);
	all_data.dongles = dongles;
	all_data.all_args = arguments;
	pthread_mutex_init(&(all_data.stop_lock), NULL);
	all_data.stop = 0;
	all_data.unavailable_dongles = init_unavailable(
			all_data.all_args.number_of_coders);
	all_data.cooldown_until = init_cooldowns(
			all_data.all_args.number_of_coders);
	heap = create_heap(&all_data);
	create_programmers(arguments.number_of_coders, &all_data);
	pthread_create(&all_data.monitoring,
		NULL, monitor, (void *)(&all_data));
	pthread_join(all_data.monitoring, NULL);
	i = 0;
	while (i < all_data.all_args.number_of_coders)
	{
		pthread_join(all_data.pm[i].prog, NULL);
		i++;
	}
	i = 0;
	while (i < all_data.all_args.number_of_coders)
	{
		pthread_mutex_destroy(&dongles[i]);
		pthread_mutex_destroy(&all_data.pm[i].state_lock);
		i++;
	}
	pthread_mutex_destroy(&all_data.stop_lock);
	pthread_mutex_destroy(&heap->key);
	pthread_cond_destroy(&heap->queue);
	free(dongles);
	free(all_data.unavailable_dongles);
	free(all_data.pm);
	free(heap->programmers);
	free(heap);
	free(all_data.cooldown_until);
	return (0);
}
