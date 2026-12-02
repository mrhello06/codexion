/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:32:06 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 18:53:26 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static int	is_num(char *s)
{
	int	i;

	if (*s == '+')
		s++;
	while (*s == '0' && s[1])
		s++;
	i = 0;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	if (i > 10 || (i == 10 && strcmp(s, "2147483647") > 0))
		return (0);
	return (1);
}

void	valuate(char **argv, t_args *arguments)
{
	arguments->number_of_coders = atoi(argv[1]);
	arguments->time_to_burnout = atoi(argv[2]);
	arguments->time_to_compile = atoi(argv[3]);
	arguments->time_to_debug = atoi(argv[4]);
	arguments->time_to_refactor = atoi(argv[5]);
	arguments->number_of_compiles_required = atoi(argv[6]);
	arguments->dongle_cooldown = atoi(argv[7]);
	arguments->scheduler = argv[8];
}

int	parse(int argc, char **argv, t_args *arguments)
{
	int	i;

	if (argc != 9)
	{
		fprintf(stderr, "Error: Wrong amount of arguments\n");
		return (0);
	}
	i = 1;
	while (i <= 7)
	{
		if (!is_num(argv[i]) || (i == 1 && atoi(argv[i]) == 0)
			|| (i == 6 && atoi(argv[i]) == 0))
		{
			fprintf(stderr, "Error: Invalid Parameter '%s'\n", argv[i]);
			return (0);
		}
		i++;
	}
	if (!(strcmp("fifo", argv[8]) == 0 || strcmp("edf", argv[8]) == 0))
	{
		fprintf(stderr, "Error: Invalid Scheduler\n");
		return (0);
	}
	valuate(argv, arguments);
	return (1);
}
