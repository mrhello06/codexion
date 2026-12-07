/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:07:36 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 15:14:03 by anhambar         ###   ########.fr       */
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
	if (n < 2)
		return (1);
	now = show_time(&all->start);
	if (!is_dongle_ready(all, data->id, now)
		|| !is_dongle_ready(all, (data->id + 1) % n, now))
		return (1);
	if (has_neighbor_priority(data))
		return (1);
	return (0);
}

void	wait_cooldown(t_prog_meta *data, long wait_until)
{
	long	now;

	while (!is_stopped(data->all_data))
	{
		now = show_time(&data->all_data->start);
		if (now >= wait_until)
			break ;
		if (wait_until - now > 1)
			usleep((wait_until - now - 1) * 1000);
		else
			usleep(200);
	}
}
