/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:11:51 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 15:10:17 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	are_finished(t_meta *all_data)
{
	int	i;
	int	temp;
	int	compiles_required;

	i = 0;
	temp = -1;
	compiles_required = all_data->all_args.number_of_compiles_required;
	while (i < all_data->all_args.number_of_coders)
	{
		pthread_mutex_lock(&all_data->pm[i].state_lock);
		if (all_data->pm[i].compiles_done < compiles_required)
			temp = 0;
		pthread_mutex_unlock(&all_data->pm[i].state_lock);
		if (temp == 0)
			return (temp);
		i++;
	}
	return (1);
}

int	check_burnout(t_meta *all_data, int i)
{
	long	elapsed;
	int		done;

	pthread_mutex_lock(&all_data->pm[i].state_lock);
	elapsed = show_time(&all_data->start) - all_data->pm[i].last_compile_time;
	done = all_data->pm[i].compiles_done
		>= all_data->all_args.number_of_compiles_required;
	pthread_mutex_unlock(&all_data->pm[i].state_lock);
	if (!done && elapsed >= all_data->all_args.time_to_burnout)
	{
		pthread_mutex_lock(&all_data->stop_lock);
		all_data->stop = 1;
		pthread_cond_broadcast(&all_data->heap->queue);
		printf("%ld %d burned out\n", show_time(&all_data->start), i + 1);
		pthread_mutex_unlock(&all_data->stop_lock);
		pthread_mutex_lock(&all_data->heap->key);
		pthread_cond_broadcast(&all_data->heap->queue);
		pthread_mutex_unlock(&all_data->heap->key);
		return (1);
	}
	return (0);
}

void	*monitor(void *arg)
{
	t_meta	*all_data;
	int		i;

	all_data = (t_meta *)arg;
	while (are_finished(all_data) == 0)
	{
		i = 0;
		while (i < all_data->all_args.number_of_coders)
		{
			if (check_burnout(all_data, i) == 1)
				return (NULL);
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}
