/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:32:06 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/01 17:50:19 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	parse(char **argv, args *arguments)
{

	arguments->number_of_coders = atoi(argv[1]);
	arguments->time_to_burnout = atoi(argv[2]);
	arguments->time_to_compile = atoi(argv[3]);
	arguments->time_to_debug = atoi(argv[4]);
	arguments->time_to_refactor = atoi(argv[5]);
	arguments->number_of_compiles_required = atoi(argv[6]);
	arguments->dongle_cooldown = atoi(argv[7]);
	if (strcmp("fifo", argv[8]) == 0 || strcmp("edf", argv[8]) == 0)
	{
		arguments->scheduler = argv[8];
	}
	else
	{
		printf("INVALID SCHEDULER\n");
		return (0);
	}
	return (1);
}