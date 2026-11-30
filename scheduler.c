/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:04:38 by anhambar          #+#    #+#             */
/*   Updated: 2026/11/30 18:31:14 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	prioritize(prog_meta *prog)
{
	int	burnout_time;

	burnout_time = prog->all_data->all_args.time_to_burnout;
	if (strcmp(prog->all_data->all_args.scheduler, "edf") == 0)
		prog->priority = prog->last_compile_time + burnout_time;
	else if (strcmp(prog->all_data->all_args.scheduler, "fifo") == 0)
		prog->priority = show_time(&prog->all_data->start);
}
