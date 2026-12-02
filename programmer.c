/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   programmer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:01:20 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 16:22:10 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	compile(t_prog_meta *data)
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
	put_dongles(dongle1, dongle2, data);
}

void	chores(t_prog_meta *data, char *chore)
{
	if (is_stopped(data->all_data))
		return ;
	print_status(data, chore);
	if (strcmp(chore, "is debugging") == 0)
		usleep(data->all_data->all_args.time_to_debug * 1000);
	else
		usleep(data->all_data->all_args.time_to_refactor * 1000);
}

void	*programmer(void *arg)
{
	t_prog_meta		*data;
	int				i;

	data = (t_prog_meta *)arg;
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
