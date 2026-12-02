/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:37:34 by anhambar          #+#    #+#             */
/*   Updated: 2026/12/02 17:04:49 by anhambar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	parent(int i)
{
	return ((i - 1) / 2);
}

int	left_child(int i)
{
	return ((2 * i) + 1);
}

int	right_child(int i)
{
	return ((2 * i) + 2);
}

void	swap(t_prog_meta **a, t_prog_meta **b)
{
	t_prog_meta	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}
