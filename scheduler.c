/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:04:38 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 19:02:19 by anhambar         ###   ########.fr       */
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

int	has_neighbor_priority(t_prog_meta *data)
{
	t_heap_ds	*heap;
	t_prog_meta	*other;
	int			n;
	int			i;

	heap = data->all_data->heap;
	n = data->all_data->all_args.number_of_coders;
	i = 0;
	while (i < heap->size)
	{
		other = heap->programmers[i];
		if (other->id != data->id && is_higher(other, data)
			&& ((other->id + 1) % n == data->id
				|| (data->id + 1) % n == other->id))
			return (1);
		i++;
	}
	return (0);
}
