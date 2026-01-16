/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:12:22 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/18 15:27:13 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	hook_loop(void *params)
{
	static int		frame = 0;
	static double	last_time = 0;
	double			current_time;
	t_map			*map;

	hook_actions(params);
	current_time = mlx_get_time();
	if (current_time - last_time >= 1.0 / 60)
	{
		map = (t_map *)params;
		frame++;
		if (frame >= 4)
		{
			map->stage++;
			frame = 0;
		}
		if (map->stage >= 8)
			map->stage = 0;
		hook_events(map);
		display_walls(map);
		display_map(map);
		last_time = current_time;
	}
}
