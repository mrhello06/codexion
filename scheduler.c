/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:04:38 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/03 20:14:40 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	prioritize(t_prog_meta *prog)
{
	int		burnout_time;
	char	*scheduler;

	scheduler = prog->all_data->all_args.scheduler;
	burnout_time = prog->all_data->all_args.time_to_burnout;
	if (strcmp(scheduler, "edf") == 0)
		prog->priority = prog->last_compile_time + burnout_time;
	else if (strcmp(scheduler, "fifo") == 0)
		prog->priority = prog->all_data->heap->seq++;
}

int	is_dongle_ready(t_meta *all, int id, long now)
{
	return (all->unavailable_dongles[id] == 1
		&& now >= all->cooldown_until[id]);
}

int	can_neighbor_take(t_meta *all, t_prog_meta *other,
	t_prog_meta *data, int n)
{
	long	now;

	now = show_time(&all->start);
	if (other->id == (data->id - 1 + n) % n && is_higher(other, data))
		return (is_dongle_ready(all, other->id, now));
	if (other->id == (data->id + 1) % n && is_higher(other, data))
		return (is_dongle_ready(all, (other->id + 1) % n, now));
	return (0);
}

int	has_neighbor_priority(t_prog_meta *data)
{
	t_heap_ds	*heap;
	int			n;
	int			i;

	heap = data->all_data->heap;
	n = data->all_data->all_args.number_of_coders;
	i = 0;
	while (i < heap->size)
	{
		if (can_neighbor_take(data->all_data,
				heap->programmers[i], data, n))
			return (1);
		i++;
	}
	return (0);
}
