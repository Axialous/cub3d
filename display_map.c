/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_map.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: epasseri <epasseri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:12:22 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/18 13:37:47 by epasseri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	put_pixel(t_map *map, int x, int y, char *type)
{
	if (x < 0 || x >= map->mlx->width || y < 0 || y >= map->mlx->height)
		return ;
	if (sqrt((x - 160) * (x - 160) + (y - 160) * (y - 160)) > 128)
		return ;
	else if (sqrt((x - 160) * (x - 160) + (y - 160) * (y - 160)) > 126)
		mlx_put_pixel(map->window, x, y, 0xFFFFFFFF);
	else if (sqrt((x - 160) * (x - 160) + (y - 160) * (y - 160)) <= 4)
		mlx_put_pixel(map->window, x, y, 0xFFFFFFFF);
	else if (ft_strcmp("floor", type) == 0)
		mlx_put_pixel(map->window, x, y, map->color_f);
	else if (ft_strcmp("wall", type) == 0)
		mlx_put_pixel(map->window, x, y, 0x000000FF);
	else if (ft_strcmp("border", type) == 0)
		mlx_put_pixel(map->window, x, y, 0xFFFFFFFF);
	else if (ft_strcmp("door", type) == 0)
		mlx_put_pixel(map->window, x, y, 0xFFFFFFFF);
}

static void	put_square(t_map *map, int x, int y, char *type)
{
	int	x_p;
	int	y_p;

	y_p = -1;
	while (++y_p < TILE_SIZE)
	{
		x_p = -1;
		while (++x_p < TILE_SIZE)
		{
			if (ft_strcmp("wall", type) == 0 && (x_p <= 1
					|| x_p >= TILE_SIZE - 2
					|| y_p <= 1
					|| y_p >= TILE_SIZE - 2))
				put_pixel(map, x + x_p, y + y_p, "border");
			else
				put_pixel(map, x + x_p, y + y_p, type);
		}
	}
}

void	display_map(t_map *map)
{
	int	x;
	int	y;

	if (map->mlx->height < 320 || map->mlx->width < 320)
		return ;
	y = -1;
	while (++y < map->h)
	{
		x = -1;
		while (++x < map->w)
		{
			if (map->tiles[y][x] == TILE_FLOOR)
				put_square(map, 160 + (x - map->pos_x) * TILE_SIZE,
					160 + (y - map->pos_y) * TILE_SIZE, "floor");
			else if (map->tiles[y][x] == TILE_WALL)
			{
				put_square(map, 160 + (x - map->pos_x) * TILE_SIZE,
					160 + (y - map->pos_y) * TILE_SIZE, "wall");
			}
			else if (map->tiles[y][x] == TILE_OPEN_DOOR
				|| map->tiles[y][x] == TILE_CLOSE_DOOR)
				put_square(map, 160 + (x - map->pos_x) * TILE_SIZE,
					160 + (y - map->pos_y) * TILE_SIZE, "door");
		}
	}
}
