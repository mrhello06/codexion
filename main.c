/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 16:47:45 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/01 17:48:59 by anhambar         ###   ########.fr       */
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

// args	init_args(void)
// {
// 	args	arguments;

// 	arguments.number_of_coders = 7;
// 	arguments.time_to_burnout = 2300;
// 	arguments.time_to_compile = 100;
// 	arguments.time_to_debug = 100;
// 	arguments.time_to_refactor = 100;
// 	arguments.number_of_compiles_required = 2;
// 	arguments.dongle_cooldown = 100;
// 	arguments.scheduler = "edf";
// 	return (arguments);
// }

int	are_finished(meta *all_data)
{
	int	i;
	int	temp;
	int	compiles_required;

	i = 0;
	temp = -1;
	compiles_required = all_data->all_args.number_of_compiles_required;
	while (i < all_data->all_args.number_of_coders)
	{
		pthread_mutex_lock(&all_data->pm[i].state_lock);
		if (all_data->pm[i].compiles_done < compiles_required)
			temp = 0;
		pthread_mutex_unlock(&all_data->pm[i].state_lock);
		if (temp == 0)
			return (temp);
		i++;
	}
	return (1);
}

int	check_burnout(meta *all_data, int i)
{
	long	elapsed;
	int		done;

	pthread_mutex_lock(&all_data->pm[i].state_lock);
	elapsed = show_time(&all_data->start) - all_data->pm[i].last_compile_time;
	done = all_data->pm[i].compiles_done
		>= all_data->all_args.number_of_compiles_required;
	pthread_mutex_unlock(&all_data->pm[i].state_lock);
	if (!done && elapsed >= all_data->all_args.time_to_burnout)
	{
		pthread_mutex_lock(&all_data->stop_lock);
		all_data->stop = 1;
		printf("%ld %d burned out\n", show_time(&all_data->start), i + 1);
		pthread_mutex_unlock(&all_data->stop_lock);
		pthread_mutex_lock(&all_data->heap->key);
		pthread_cond_broadcast(&all_data->heap->queue);
		pthread_mutex_unlock(&all_data->heap->key);
		return (1);
	}
	return (0);
}

void	*monitor(void *arg)
{
	meta	*all_data;
	int		i;

	all_data = (meta *)arg;
	while (are_finished(all_data) == 0)
	{
		i = 0;
		while (i < all_data->all_args.number_of_coders)
		{
			if (check_burnout(all_data, i) == 1)
			{
				return (NULL);
			}
			i++;
		}
		usleep(1000);
	}
	return (NULL);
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
	argc = 0;
	if(parse(argv, &arguments) == 0)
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
