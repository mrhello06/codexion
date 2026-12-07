/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:12:29 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 17:21:19 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

pthread_mutex_t	*create_dongles(int number_of_coders)
{
	pthread_mutex_t	*dongles;
	int				i;

	dongles = malloc(sizeof(pthread_mutex_t) * number_of_coders);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < number_of_coders)
	{
		pthread_mutex_init(&dongles[i], NULL);
		i++;
	}
	return (dongles);
}

int	acquire_dongles(pthread_mutex_t *d1, pthread_mutex_t *d2,
				t_prog_meta *data)
{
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

static void	wait_for_turn(t_prog_meta *data)
{
	long	wait_until;

	while (should_wait(data) != 0)
	{
		wait_until = get_cooldown_wait(data);
		if (wait_until > 0)
		{
			pthread_mutex_unlock(&data->all_data->heap->key);
			wait_cooldown(data, wait_until);
			pthread_mutex_lock(&data->all_data->heap->key);
		}
		else
			pthread_cond_wait(&data->all_data->heap->queue,
				&data->all_data->heap->key);
	}
}

int	take_dongles(pthread_mutex_t *d1,
	pthread_mutex_t *d2, t_prog_meta *data)
{
	int	n;

	n = data->all_data->all_args.number_of_coders;
	pthread_mutex_lock(&data->all_data->heap->key);
	pthread_mutex_lock(&data->state_lock);
	prioritize(data);
	insert(data->all_data->heap, data);
	pthread_mutex_unlock(&data->state_lock);
	wait_for_turn(data);
	remove_from_heap(data->all_data->heap, data);
	if (is_stopped(data->all_data))
	{
		pthread_mutex_unlock(&data->all_data->heap->key);
		return (0);
	}
	data->all_data->unavailable_dongles[data->id] = 0;
	data->all_data->unavailable_dongles[(data->id + 1) % n] = 0;
	pthread_cond_broadcast(&data->all_data->heap->queue);
	pthread_mutex_unlock(&data->all_data->heap->key);
	return (acquire_dongles(d1, d2, data));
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
	data->all_data->unavailable_dongles[data->id] = 1;
	data->all_data->unavailable_dongles[(data->id + 1) % n] = 1;
	pthread_cond_broadcast(&data->all_data->heap->queue);
	pthread_mutex_unlock(&data->all_data->heap->key);
}
