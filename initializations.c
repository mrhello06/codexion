/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:39:45 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 16:06:10 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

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

t_heap_ds	*init_all(t_meta *all_data, t_args arguments)
{
	all_data->dongles = create_dongles(arguments.number_of_coders);
	all_data->all_args = arguments;
	pthread_mutex_init(&(all_data->stop_lock), NULL);
	all_data->stop = 0;
	all_data->unavailable_dongles = init_unavailable(
			all_data->all_args.number_of_coders);
	all_data->cooldown_until = init_cooldowns(
			all_data->all_args.number_of_coders);
	return (create_heap(all_data));
}

void	print_compile(t_prog_meta *data)
{
	t_meta	*all;
	long	now;

	all = data->all_data;
	pthread_mutex_lock(&all->stop_lock);
	if (!all->stop)
	{
		now = show_time(&all->start);
		printf("%ld %d has taken a dongle\n", now, data->id + 1);
		printf("%ld %d has taken a dongle\n", now, data->id + 1);
		printf("%ld %d is compiling\n", now, data->id + 1);
	}
	pthread_mutex_unlock(&all->stop_lock);
}
