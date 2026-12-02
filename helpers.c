/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:07:36 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 17:01:59 by anhambar         ###   ########.fr       */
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

int	is_stopped(t_meta *all_data)
{
	int	stopped;

	pthread_mutex_lock(&all_data->stop_lock);
	stopped = all_data->stop;
	pthread_mutex_unlock(&all_data->stop_lock);
	return (stopped);
}

void	wait_cooldown(t_prog_meta *data, long wait_until)
{
	while (!is_stopped(data->all_data)
		&& show_time(&data->all_data->start) < wait_until)
		usleep(500);
}

void	print_status(t_prog_meta *data, char *msg)
{
	pthread_mutex_lock(&data->all_data->stop_lock);
	if (!data->all_data->stop)
		printf("%ld %d %s\n",
			show_time(&data->all_data->start), data->id + 1, msg);
	pthread_mutex_unlock(&data->all_data->stop_lock);
}

int	should_wait(t_prog_meta *data)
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
	if (data->all_data->heap->programmers[0]->id != data->id)
		return (1);
	return (0);
}
