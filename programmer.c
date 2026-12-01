/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   programmer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:01:20 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/01 17:32:43 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

long	show_time(struct timeval *start_time)
{
	struct timeval	current;

	gettimeofday(&current, NULL);
	return ((current.tv_sec - (*start_time).tv_sec) * 1000
		+ (current.tv_usec - (*start_time).tv_usec) / 1000);
}

int	is_stopped(meta *all_data)
{
	int	stopped;

	pthread_mutex_lock(&all_data->stop_lock);
	stopped = all_data->stop;
	pthread_mutex_unlock(&all_data->stop_lock);
	return (stopped);
}

static void	wait_cooldown(prog_meta *data, long wait_until)
{
	while (!is_stopped(data->all_data)
		&& show_time(&data->all_data->start) < wait_until)
		usleep(500);
}

void	print_status(prog_meta *data, char *msg)
{
	pthread_mutex_lock(&data->all_data->stop_lock);
	if (!data->all_data->stop)
		printf("%ld %d %s\n",
			show_time(&data->all_data->start), data->id + 1, msg);
	pthread_mutex_unlock(&data->all_data->stop_lock);
}

int	should_wait(prog_meta *data)
{
	int	n;

	if (is_stopped(data->all_data))
		return (0);
	n = data->all_data->all_args.number_of_coders;
	if (n == 1)
		return (1);
	if (data->all_data->unavailable_dongles[data->id] == 0
		|| data->all_data->unavailable_dongles[(data->id + 1) % n] == 0)
		return (1);
	if (data->all_data->heap->programmers[0].id != data->id)
		return (1);
	return (0);
}

void	take_dongles(pthread_mutex_t *d1, pthread_mutex_t *d2, prog_meta *data)
{
	int		n;
	long	wait_until;

	n = data->all_data->all_args.number_of_coders;
	pthread_mutex_lock(&data->all_data->heap->key);
	pthread_mutex_lock(&data->state_lock);
	prioritize(data);
	insert(data->all_data->heap, *data);
	pthread_mutex_unlock(&data->state_lock);
	while (should_wait(data))
		pthread_cond_wait(&data->all_data->heap->queue,
			&data->all_data->heap->key);
	if (is_stopped(data->all_data))
	{
		pthread_mutex_unlock(&data->all_data->heap->key);
		return ;
	}
	pop(data->all_data->heap);
	data->all_data->unavailable_dongles[data->id + 0] = 0;
	data->all_data->unavailable_dongles[(data->id + 1) % n] = 0;
	wait_until = data->all_data->cooldown_until[data->id];
	if (data->all_data->cooldown_until[(data->id + 1) % n] > wait_until)
		wait_until = data->all_data->cooldown_until[(data->id + 1) % n];
	pthread_mutex_unlock(&data->all_data->heap->key);
	wait_cooldown(data, wait_until);
	pthread_mutex_lock(d1);
	pthread_mutex_lock(d2);
	print_status(data, "has taken a dongle");
	print_status(data, "has taken a dongle");
}

void	put_dongles(pthread_mutex_t *d1, pthread_mutex_t *d2, prog_meta *data)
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

void	compile(prog_meta *data)
{
	pthread_mutex_t	*dongle1;
	pthread_mutex_t	*dongle2;
	int				number_of_coders;

	number_of_coders = data->all_data->all_args.number_of_coders;
	dongle1 = (&data->all_data->dongles[(data->id + 0)
			% number_of_coders]);
	dongle2 = (&data->all_data->dongles[(data->id + 1)
			% number_of_coders]);
	take_dongles(dongle1, dongle2, data);
	if (is_stopped(data->all_data))
		return ;
	print_status(data, "is compiling");
	pthread_mutex_lock(&data->state_lock);
	data->last_compile_time = show_time(&data->all_data->start);
	pthread_mutex_unlock(&data->state_lock);
	usleep(data->all_data->all_args.time_to_compile * 1000);
	pthread_mutex_lock(&data->state_lock);
	data->compiles_done++;
	pthread_mutex_unlock(&data->state_lock);
	put_dongles(dongle1, dongle2, data); //pp
}

void	chores(prog_meta *data, char *chore)
{
	if (is_stopped(data->all_data))
		return ;
	print_status(data, chore); //test ignore
	if (strcmp(chore, "is debugging") == 0)
		usleep(data->all_data->all_args.time_to_debug * 1000);
	else
		usleep(data->all_data->all_args.time_to_refactor * 1000);
}

void	*programmer(void *arg)
{
	prog_meta		*data;
	int				i;

	data = (prog_meta *)arg;
	i = 0;
	while (i < data->all_data->all_args.number_of_compiles_required
		&& !is_stopped(data->all_data))
	{
		compile(data);
		chores(data, "is debugging");
		chores(data, "is refactoring");
		i++;
	}
	return (NULL);
}
