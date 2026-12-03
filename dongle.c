/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:12:29 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/03 20:12:27 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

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

int	acquire_dongles(pthread_mutex_t *d1, pthread_mutex_t *d2,
				t_prog_meta *data, long wait_until)
{
	wait_cooldown(data, wait_until);
	if (is_stopped(data->all_data))
		return (0);
	if (d1 < d2)
	{
		pthread_mutex_lock(d1);
		pthread_mutex_lock(d2);
	}
	else
	{
		pthread_mutex_lock(d2);
		pthread_mutex_lock(d1);
	}
	print_compile(data);
	return (1);
}

int	take_dongles(pthread_mutex_t *d1,
	pthread_mutex_t *d2, t_prog_meta *data)
{
	int		n;
	long	wait_until;

	n = data->all_data->all_args.number_of_coders;
	pthread_mutex_lock(&data->all_data->heap->key);
	pthread_mutex_lock(&data->state_lock);
	prioritize(data);
	insert(data->all_data->heap, data);
	pthread_mutex_unlock(&data->state_lock);
	while (should_wait(data) != 0)
		pthread_cond_wait(&data->all_data->heap->queue,
			&data->all_data->heap->key);
	if (is_stopped(data->all_data))
	{
		pthread_mutex_unlock(&data->all_data->heap->key);
		return (0);
	}
	remove_from_heap(data->all_data->heap, data);
	data->all_data->unavailable_dongles[data->id] = 0;
	data->all_data->unavailable_dongles[(data->id + 1) % n] = 0;
	wait_until = data->all_data->cooldown_until[data->id % n];
	if (data->all_data->cooldown_until[(data->id + 1) % n] > wait_until)
		wait_until = data->all_data->cooldown_until[(data->id + 1) % n];
	pthread_mutex_unlock(&data->all_data->heap->key);
	return (acquire_dongles(d1, d2, data, wait_until));
}

void	put_dongles(pthread_mutex_t *d1, pthread_mutex_t *d2, t_prog_meta *data)
{
	int		n;
	long	ready_at;

	n = data->all_data->all_args.number_of_coders;
	pthread_mutex_unlock(d1);
	pthread_mutex_unlock(d2);
	pthread_mutex_lock(&data->all_data->heap->key);
	ready_at = show_time(&data->all_data->start)
		+ data->all_data->all_args.dongle_cooldown;
	data->all_data->cooldown_until[data->id] = ready_at;
	data->all_data->cooldown_until[(data->id + 1) % n] = ready_at;
	data->all_data->unavailable_dongles[data->id + 0] = 1;
	data->all_data->unavailable_dongles[(data->id + 1) % n] = 1;
	pthread_cond_broadcast(&data->all_data->heap->queue);
	pthread_mutex_unlock(&data->all_data->heap->key);
}
