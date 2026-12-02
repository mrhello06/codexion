/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:04:38 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 16:22:25 by anhambar         ###   ########.fr       */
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
		prog->priority = show_time(&prog->all_data->start);
}
