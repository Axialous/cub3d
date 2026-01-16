/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_cam.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:12:22 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/18 10:20:08 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	turn_x_to(t_map *map, double dir_x)
{
	map->dir_x = dir_x;
	if (map->dir_x >= M_PI * 2)
		map->dir_x -= M_PI * 2;
	if (map->dir_x < 0)
		map->dir_x += M_PI * 2;
}

static void	turn_y_to(t_map *map, double dir_y)
{
	map->dir_y = dir_y;
	if (map->dir_y > M_PI)
		map->dir_y = M_PI;
	if (map->dir_y < 0)
		map->dir_y = 0;
}

void	cam_events(t_map *map)
{
	if (mlx_is_key_down(map->mlx, MLX_KEY_UP))
		turn_y_to(map, map->dir_y + SENSITIVITY);
	if (mlx_is_key_down(map->mlx, MLX_KEY_DOWN))
		turn_y_to(map, map->dir_y - SENSITIVITY);
	if (mlx_is_key_down(map->mlx, MLX_KEY_RIGHT))
		turn_x_to(map, map->dir_x += SENSITIVITY);
	if (mlx_is_key_down(map->mlx, MLX_KEY_LEFT))
		turn_x_to(map, map->dir_x -= SENSITIVITY);
}

void	hook_mouse(double x, double y, void *params)
{
	t_map	*map;

	map = (t_map *)params;
	mlx_set_mouse_pos(map->mlx, map->mlx->width / 2, map->mlx->height / 2);
	turn_y_to(map,
		map->dir_y - ((y - map->mlx->height / 2) / 250 * SENSITIVITY));
	turn_x_to(map,
		map->dir_x + ((x - map->mlx->width / 2) / 250 * SENSITIVITY));
}
