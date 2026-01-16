/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:12:22 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/19 12:03:03 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	handle_door(t_map *map, int x, int y)
{
	double	c;

	c = 0.25;
	if (map->tiles[y][x] == TILE_CLOSE_DOOR)
		map->tiles[y][x] = TILE_OPEN_DOOR;
	else if (map->tiles[y][x] == TILE_OPEN_DOOR)
	{
		if (((int)(map->pos_x - c / 2) != x
			&& (int)(map->pos_x + c / 2) != x)
			|| ((int)(map->pos_y - c / 2) != y
			&& (int)(map->pos_y + c / 2) != y))
			map->tiles[y][x] = TILE_CLOSE_DOOR;
	}
	return (0);
}

void	hook_events(t_map *map)
{
	cam_events(map);
	move_events(map);
}

void	hook_actions(t_map *map)
{
	static int	flag = 0;

	if (mlx_is_key_down(map->mlx, MLX_KEY_ESCAPE))
		mlx_close_window(map->mlx);
	if (mlx_is_key_down(map->mlx, MLX_KEY_E))
	{
		if (!flag)
		{
			handle_door(map, map->pos_x + 1, map->pos_y);
			handle_door(map, map->pos_x - 1, map->pos_y);
			handle_door(map, map->pos_x, map->pos_y + 1);
			handle_door(map, map->pos_x, map->pos_y - 1);
		}
		flag = 1;
	}
	else
		flag = 0;
}
