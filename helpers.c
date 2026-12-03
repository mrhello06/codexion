/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:07:36 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/03 20:15:19 by anhambar         ###   ########.fr       */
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
	t_meta	*all;
	int		n;
	long	now;

	all = data->all_data;
	if (is_stopped(all))
		return (0);
	n = all->all_args.number_of_coders;
	now = show_time(&all->start);
	if (!is_dongle_ready(all, data->id, now)
		|| !is_dongle_ready(all, (data->id + 1) % n, now))
		return (1);
	if (has_neighbor_priority(data))
		return (1);
	return (0);
}
