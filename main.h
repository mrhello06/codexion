/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:32:09 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/01 19:12:29 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>

typedef struct programmer		prog_meta;
typedef struct data				meta;
typedef struct priority_queue	heap_ds;

typedef struct arguments
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}	args;

typedef struct data
{
	pthread_t		monitoring;
	prog_meta		*pm;
	args			all_args;
	struct timeval	start;
	pthread_mutex_t	*dongles;
	heap_ds			*heap;
	int				*unavailable_dongles;
	int				stop; // <-new
	pthread_mutex_t	stop_lock; // <- new
	long			*cooldown_until; //<-new
}	meta;

typedef struct programmer
{
	pthread_t		prog;
	int				id;
	long int		last_compile_time;
	meta			*all_data;
	int				priority;
	int				compiles_done; // <- new
	pthread_mutex_t	state_lock; // <- new
}	prog_meta;

typedef struct priority_queue
{
	prog_meta		*programmers;
	int				capacity;
	int				size;
	pthread_mutex_t	key;
	pthread_cond_t	queue;
}	heap_ds;

void			create_programmers(int number_of_coders, meta *alldata);
pthread_mutex_t	*create_dongles(int number_of_coders);
void			*programmer(void *arg);
void			scheduler(meta *all_data);
int				parent(int i);
int				left_child(int i);
int				right_child(int i);
void			swap(prog_meta *a, prog_meta *b);
heap_ds			*create_heap(meta *all_data);
int				heapify_up(heap_ds *heap, int index);
int				insert(heap_ds *heap, prog_meta el);
prog_meta		pop(heap_ds *heap);
void			prioritize(prog_meta *prog);
long			show_time(struct timeval *start_time);
int				parse(int argc, char **argv, args *arguments);
int				is_stopped(meta *all_data);
void			wait_cooldown(prog_meta *data, long wait_until);
void			print_status(prog_meta *data, char *msg);
int				should_wait(prog_meta *data);
int				are_finished(meta *all_data);
int				check_burnout(meta *all_data, int i);
void			*monitor(void *arg);
