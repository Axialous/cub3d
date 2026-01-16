/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:12:22 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/18 10:33:30 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	in_wall(t_map *map, double x, double y)
{
	if (map->tiles[(int)y][(int)x] == TILE_WALL)
		return (1);
	if (map->tiles[(int)y][(int)x] == TILE_CLOSE_DOOR)
		return (1);
	else
		return (0);
}

static void	move_to(t_map *map, double x, double y)
{
	double	c;

	c = 0.25;
	if (x > map->pos_x && (in_wall(map, x + c / 2, map->pos_y - c / 2)
			|| in_wall(map, x + c / 2, map->pos_y + c / 2)))
		x = floor(x + c / 2) - (c / 2 + 0.01);
	if (x < map->pos_x && (in_wall(map, x - c / 2, map->pos_y - c / 2)
			|| in_wall(map, x - c / 2, map->pos_y + c / 2)))
		x = ceil(x - c / 2) + (c / 2 + 0.01);
	if (y > map->pos_y && (in_wall(map, map->pos_x - c / 2, y + c / 2)
			|| in_wall(map, map->pos_x + c / 2, y + c / 2)))
		y = floor(y + c / 2) - (c / 2 + 0.01);
	if (y < map->pos_y && (in_wall(map, map->pos_x - c / 2, y - c / 2)
			|| in_wall(map, map->pos_x + c / 2, y - c / 2)))
		y = ceil(y - c / 2) + (c / 2 + 0.01);
	map->pos_x = x;
	map->pos_y = y;
}

void	move_events(t_map *map)
{
	if (mlx_is_key_down(map->mlx, MLX_KEY_W))
		move_to(map, map->pos_x + sin(map->dir_x) * SPEED,
			map->pos_y - (cos(map->dir_x) * SPEED));
	if (mlx_is_key_down(map->mlx, MLX_KEY_S))
		move_to(map, map->pos_x + sin(map->dir_x + M_PI) * SPEED,
			map->pos_y - (cos((map->dir_x + M_PI)) * SPEED));
	if (mlx_is_key_down(map->mlx, MLX_KEY_D))
		move_to(map, map->pos_x + sin(map->dir_x + (M_PI * 0.5)) * SPEED,
			map->pos_y - (cos((map->dir_x + (M_PI * 0.5))) * SPEED));
	if (mlx_is_key_down(map->mlx, MLX_KEY_A))
		move_to(map, map->pos_x + sin(map->dir_x + (M_PI * 1.5)) * SPEED,
			map->pos_y - (cos(map->dir_x + (M_PI * 1.5)) * SPEED));
}
