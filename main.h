/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:32:09 by anhambar          #+#    #+#             */
/*   Updated: 2026/09/28 19:45:40 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>

typedef struct programmer	prog_meta;
typedef struct data			meta;

typedef struct arguments
{
	int	number_of_coders;
	int	time_to_burnout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	number_of_compiles_required;
	int	dongle_cooldown;
	int	scheduler;
}	args;

typedef struct data
{
	prog_meta		*pm;
	args			all_args;
	struct timeval	start;
	pthread_mutex_t	*dongles;
}	meta;

typedef struct programmer
{
	pthread_t	prog;
	int			id;
	meta		*all_data;
}	prog_meta;

void			create_programmers(int number_of_coders, meta *alldata);
pthread_mutex_t	*create_dongles(int number_of_coders);
void			*programmer(void *arg);
