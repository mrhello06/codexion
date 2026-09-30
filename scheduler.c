/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:04:38 by anhambar          #+#    #+#             */
/*   Updated: 2026/09/30 18:03:11 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void scheduler(meta *all_data)
{
	for (int i = 0; i < all_data->all_args.number_of_coders; i++)
	{
		printf("%ld\n", all_data->pm[i].last_compile_time);
	}
}

void prioritize(meta *all_data)
{
	int	i;

	i = 0;
	if (strcmp(all_data->all_args.scheduler, "fifo") == 0)
	{
		while (i < all_data->all_args.number_of_coders)
		{
			
		}
	}
	else if (strcmp(all_data->all_args.scheduler, "edf") == 0)
	{
		printf("edf");
	}
}