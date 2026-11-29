/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 16:47:45 by anhambar          #+#    #+#             */
/*   Updated: 2026/10/05 19:35:54 by anhambar         ###   ########.fr       */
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
		(alldata->pm)[i].all_data = alldata;
		pthread_create(&((alldata->pm)[i].prog),
			NULL, programmer, (void *)(&alldata->pm[i]));
		i++;
	}
}

int		*init_unavailable(int number_of_coders)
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

args	init_args(void)
{
	args	arguments;

	arguments.number_of_coders = 6;
	arguments.time_to_burnout = 5000;
	arguments.time_to_compile = 100;
	arguments.time_to_debug = 100;
	arguments.time_to_refactor = 100;
	arguments.number_of_compiles_required = 2;
	arguments.dongle_cooldown = 100;
	arguments.scheduler = "edf";
	return (arguments);
}

int	main(void)
{
	struct timeval	start;
	int				i;
	pthread_mutex_t	*dongles;
	meta			all_data;
	args			arguments;
	heap_ds			*heap;

	gettimeofday(&start, NULL);
	all_data.start = start;
	arguments = init_args();
	dongles = create_dongles(arguments.number_of_coders);
	all_data.dongles = dongles;
	all_data.all_args = arguments;

	all_data.unavailable_dongles = init_unavailable(
			all_data.all_args.number_of_coders);
	heap = create_heap(&all_data);
	create_programmers(arguments.number_of_coders, &all_data);
	i = 0;
	while (i < all_data.all_args.number_of_coders)
	{
		pthread_join((all_data.pm)[i].prog, NULL);
		i++;
	}
	printf("PRINTING LAST COMPILE TIMES\n");
	scheduler(&all_data);
	free(dongles);
	free(all_data.pm);
	return (0);
}
