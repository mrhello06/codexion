/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   programmer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:01:20 by anhambar          #+#    #+#             */
/*   Updated: 2026/10/05 19:55:14 by anhambar         ###   ########.fr       */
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

void	lock_unlock(pthread_mutex_t *dongle1, pthread_mutex_t *dongle2, int to_lock, prog_meta *data) // WANT A DONGLE!!! must ask permission from the scheduler
{
	if (to_lock != 0)
	{
		// pthread_mutex_lock(&data->all_data->heap->key); // ???
		// pthread_mutex_unlock(&data->all_data->heap->key); // ???
		
		
		pthread_mutex_lock(dongle1);
		pthread_mutex_lock(dongle2);
		printf("%ld %d has taken a dongle\n",
			show_time(&data->all_data->start), (data->id + 1));
		printf("%ld %d has taken a dongle\n",
			show_time(&data->all_data->start), (data->id + 1));
	}
	else if (to_lock == 0)
	{
		pthread_mutex_unlock(dongle1);
		pthread_mutex_unlock(dongle2);
	}
}

void	compile(prog_meta *data)
{
	pthread_mutex_t	*dongle1;
	pthread_mutex_t	*dongle2;

	dongle1 = (&data->all_data->dongles[(data->id + 0)
			% data->all_data->all_args.number_of_coders]);
	dongle2 = (&data->all_data->dongles[(data->id + 1)
			% data->all_data->all_args.number_of_coders]);
			
	insert(data->all_data->heap, *data);
			
	data->all_data->unavailable_dongles[data->id + 0] = 0;
	data->all_data->unavailable_dongles[data->id + 1] = 0;
	if (data->all_data->unavailable_dongles[data->id + 0] == 0 ||
		data->all_data->unavailable_dongles[data->id + 1] == 0)
	{
		pthread_cond_wait		
	}
	lock_unlock(dongle1, dongle2, 1, data);
	printf("%ld %d is compiling\n", show_time(&data->all_data->start), (data->id + 1));
	data->last_compile_time = show_time(&data->all_data->start);
	usleep(data->all_data->all_args.time_to_compile * 1000);
	usleep(data->all_data->all_args.dongle_cooldown * 1000); // COOLDOWN
	data->all_data->unavailable_dongles[data->id + 0] = 1;
	data->all_data->unavailable_dongles[data->id + 1] = 1;
	lock_unlock(dongle1, dongle2, 0, data);
}

void	chores(prog_meta *data, char *chore)
{
	printf("%ld %d %s\n",
		show_time(&data->all_data->start), (data->id + 1), chore);
	if (strcmp(chore, "debugging") == 0)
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
	while(i < data->all_data->all_args.number_of_compiles_required)
	{	
		compile(data);
		chores(data, "debugging");
		chores(data, "refactoring");
		i++;
	}
	return (NULL);
}
