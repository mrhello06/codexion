/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:32:09 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/07 17:27:05 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <string.h>

typedef struct programmer		t_prog_meta;
typedef struct data				t_meta;
typedef struct priority_queue	t_heap_ds;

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
}	t_args;

typedef struct data
{
	pthread_t		monitoring;
	t_prog_meta		*pm;
	t_args			all_args;
	struct timeval	start;
	pthread_mutex_t	*dongles;
	t_heap_ds		*heap;
	int				*unavailable_dongles;
	int				stop;
	pthread_mutex_t	stop_lock;
	long			*cooldown_until;
}	t_meta;

typedef struct programmer
{
	pthread_t		prog;
	int				id;
	long int		last_compile_time;
	t_meta			*all_data;
	long			priority;
	int				compiles_done;
	pthread_mutex_t	state_lock;
}	t_prog_meta;

typedef struct priority_queue
{
	t_prog_meta		**programmers;
	int				capacity;
	int				size;
	pthread_mutex_t	key;
	pthread_cond_t	queue;
	long			seq;
}	t_heap_ds;

int				create_programmers(int number_of_coders, t_meta *alldata);
pthread_mutex_t	*create_dongles(int number_of_coders);
void			*programmer(void *arg);
int				parent(int i);
int				left_child(int i);
int				right_child(int i);
void			swap(t_prog_meta **a, t_prog_meta **b);
t_heap_ds		*create_heap(t_meta *all_data);
int				heapify_up(t_heap_ds *heap, int index);
int				insert(t_heap_ds *heap, t_prog_meta *el);
void			remove_from_heap(t_heap_ds *heap, t_prog_meta *el);
void			prioritize(t_prog_meta *prog);
long			show_time(struct timeval *start_time);
int				parse(int argc, char **argv, t_args *arguments);
int				is_stopped(t_meta *all_data);
void			wait_cooldown(t_prog_meta *data, long wait_until);
void			print_status(t_prog_meta *data, char *msg);
void			print_compile(t_prog_meta *data);
int				should_wait(t_prog_meta *data);
int				are_finished(t_meta *all_data);
int				check_burnout(t_meta *all_data, int i);
void			*monitor(void *arg);
int				take_dongles(pthread_mutex_t *d1,
					pthread_mutex_t *d2, t_prog_meta *data);
void			put_dongles(pthread_mutex_t *d1,
					pthread_mutex_t *d2, t_prog_meta *data);
int				*init_unavailable(int number_of_coders);
long			*init_cooldowns(int number_of_coders);
t_heap_ds		*init_all(t_meta *all_data, t_args arguments);
int				is_higher(t_prog_meta *a, t_prog_meta *b);
int				has_neighbor_priority(t_prog_meta *data);
int				is_dongle_ready(t_meta *all, int id, long now);
long			get_cooldown_wait(t_prog_meta *data);
int				acquire_dongles(pthread_mutex_t *d1, pthread_mutex_t *d2,
					t_prog_meta *data);

#endif
