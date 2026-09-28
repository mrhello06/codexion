/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   programmer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:01:20 by anhambar          #+#    #+#             */
/*   Updated: 2026/09/28 18:46:50 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void show_time(struct timeval *start_time)
{
	struct timeval current;
	
	gettimeofday(&current, NULL);
    printf("%ld ", (current.tv_sec - (*start_time).tv_sec) * 1000 + 
                      (current.tv_usec - (*start_time).tv_usec) / 1000);
}

void lock_unlock(pthread_mutex_t *dongle1, pthread_mutex_t *dongle2, int to_lock)
{
	if (to_lock != 0)
	{
		pthread_mutex_lock(dongle1);
		pthread_mutex_lock(dongle2);
	}
	else if (to_lock == 0)
	{
		pthread_mutex_unlock(dongle1);
		pthread_mutex_unlock(dongle2);
	}
}

void	*programmer(void *arg)
{
	prog_meta		*data;
	pthread_mutex_t *dongle1;
	pthread_mutex_t *dongle2;

	data = (prog_meta*)arg;
	dongle1 = &data->all_data->dongles[(data->id + 0) % data->all_data->all_args.number_of_coders];
	dongle2 = &data->all_data->dongles[(data->id + 1) % data->all_data->all_args.number_of_coders];
	lock_unlock(dongle1, dongle2, 1);
	show_time(&data->all_data->start);
	printf("I am programmer number %d, and I have both dongles number\n", (data->id + 1));
	usleep(data->all_data->all_args.time_to_compile * 1000);
	show_time(&data->all_data->start);
	printf("I am programmer number %d, and I left both dongles number\n", (data->id + 1));
	usleep(data->all_data->all_args.dongle_cooldown * 1000); // COOLDOWN
	lock_unlock(dongle1, dongle2, 0);
	return (NULL);
}