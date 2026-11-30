/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anhambar <anhambar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:37:34 by anhambar          #+#    #+#             */
/*   Updated: 2026/11/30 18:04:08 by anhambar         ###   ########.fr       */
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

void	swap(prog_meta *a, prog_meta *b)
{
	prog_meta	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}
