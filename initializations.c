/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:39:45 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 17:58:03 by anhambar         ###   ########.fr       */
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

static void	free_init(t_meta *all_data)
{
	free(all_data->dongles);
	free(all_data->unavailable_dongles);
	free(all_data->cooldown_until);
}

t_heap_ds	*init_all(t_meta *all_data, t_args arguments)
{
	int			n;
	t_heap_ds	*heap;

	n = arguments.number_of_coders;
	all_data->all_args = arguments;
	all_data->stop = 0;
	all_data->dongles = create_dongles(n);
	all_data->unavailable_dongles = init_unavailable(n);
	all_data->cooldown_until = init_cooldowns(n);
	if (!all_data->dongles || !all_data->unavailable_dongles
		|| !all_data->cooldown_until)
		return (free_init(all_data), NULL);
	heap = create_heap(all_data);
	if (!heap)
		return (free_init(all_data), NULL);
	pthread_mutex_init(&all_data->stop_lock, NULL);
	return (heap);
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
