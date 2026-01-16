/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_walls.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 12:12:22 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/19 13:55:04 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_ray_vars(t_map	*map, t_ray *ray, double dir)
{
	ray->ray_dir_x = cos(dir - M_PI / 2);
	ray->ray_dir_y = sin(dir - M_PI / 2);
	ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
	ray->map_x = (int)map->pos_x;
	ray->map_y = (int)map->pos_y;
	if (ray->ray_dir_x < 0)
		ray->step_x = -1;
	else
		ray->step_x = 1;
	if (ray->ray_dir_y < 0)
		ray->step_y = -1;
	else
		ray->step_y = 1;
	if (ray->ray_dir_x < 0)
		ray->side_dist_x = (map->pos_x - ray->map_x) * ray->delta_dist_x;
	else
		ray->side_dist_x = (ray->map_x + 1.0 - map->pos_x) * ray->delta_dist_x;
	if (ray->ray_dir_y < 0)
		ray->side_dist_y = (map->pos_y - ray->map_y) * ray->delta_dist_y;
	else
		ray->side_dist_y = (ray->map_y + 1.0 - map->pos_y) * ray->delta_dist_y;
}

static void	wall_dist(t_map *map, t_ray *ray)
{
	if (ray->side == 0)
		ray->dist = ray->side_dist_x - ray->delta_dist_x;
	else
		ray->dist = ray->side_dist_y - ray->delta_dist_y;
	if (ray->side == 0)
		ray->texture_x = map->pos_y + ray->dist * ray->ray_dir_y;
	else
		ray->texture_x = map->pos_x + ray->dist * ray->ray_dir_x;
	ray->texture_x -= floor(ray->texture_x);
}

static void	ray_trace(t_map *map, t_ray *ray)
{
	while (ray->map_x >= 0 && ray->map_x < map->w
		&& ray->map_y >= 0 && ray->map_y < map->h
		&& map->tiles[ray->map_y][ray->map_x] != TILE_WALL
		&& map->tiles[ray->map_y][ray->map_x] != TILE_CLOSE_DOOR)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
	}
	wall_dist(map, ray);
}

void	display_walls(t_map *map)
{
	double	camera_x;
	double	dir_ray;
	int		h;
	int		xy[2];
	t_ray	ray;

	xy[0] = 0;
	while (xy[0] < (int)map->window->width)
	{
		camera_x = 2 * xy[0] / (double)map->window->width - 1;
		dir_ray = map->dir_x + atan(camera_x * tan((double)FOV / 2));
		init_ray_vars(map, &ray, dir_ray);
		ray_trace(map, &ray);
		ray.dist *= cos(dir_ray - map->dir_x);
		h = map->window->height / ray.dist;
		h /= 2;
		draw_line(map, &ray, xy, h);
		xy[0]++;
	}
}
