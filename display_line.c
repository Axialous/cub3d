/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_line.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 09:51:20 by epasseri          #+#    #+#             */
/*   Updated: 2025/03/20 09:50:16 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static mlx_texture_t	*find_texture(t_map *map, t_ray *ray)
{
	if (map->tiles[ray->map_y][ray->map_x] == TILE_CLOSE_DOOR)
	{
		return (map->text_door);
	}
	else if (ray->side == 0)
	{
		if (ray->ray_dir_x < 0)
		{
			ray->texture_x = 1 - ray->texture_x;
			return (map->text_w);
		}
		else
			return (map->text_e);
	}
	else
	{
		if (ray->ray_dir_y < 0)
			return (map->text_n);
		else
		{
			ray->texture_x = 1 - ray->texture_x;
			return (map->text_s);
		}
	}
}

static void	check_coor(mlx_texture_t *texture, int coor_px[3])
{
	if (coor_px[1] >= (int)texture->height)
		coor_px[1] = texture->height - 1;
	if (coor_px[0] >= (int)texture->width)
		coor_px[0] = texture->width - 1;
	if (coor_px[0] < 0)
		coor_px[0] = 0;
	if (coor_px[1] < 0)
		coor_px[1] = 0;
	coor_px[2] = (coor_px[1] * texture->width + coor_px[0]) * 4;
}

static int	get_color(t_map *map, t_ray *ray, int px[3], mlx_texture_t *texture)
{
	int		rgb[3];
	double	mod;

	(void)map;
	mod = 1 - ray->dist / 25;
	if (mod < 0)
		mod = 0;
	rgb[0] = (int)(texture->pixels[px[2]] * mod);
	rgb[1] = (int)(texture->pixels[px[2] + 1] * mod);
	rgb[2] = (int)(texture->pixels[px[2] + 2] * mod);
	return (rgb[0] << 24 | rgb[1] << 16 | rgb[2] << 8 | 0xFF);
}

static void	fill_color(int from, int to, int xy[2], t_map *map)
{
	int	color;
	int	i;

	if (to == xy[1])
		color = map->color_c;
	else
		color = map->color_f;
	i = ft_max(from, 0);
	while (i < to && i < (int)map->window->height)
	{
		mlx_put_pixel(map->window, xy[0], i, color);
		i++;
	}
}

void	draw_line(t_map *m, t_ray *ray, int xy[2], int h)
{
	int				i;
	mlx_texture_t	*texture;
	int				coor_px[3];
	int				plus;

	texture = find_texture(m, ray);
	plus = 0;
	if (texture->height == texture->width * 8)
		plus = texture->height / 8 * m->stage;
	coor_px[0] = (ray->texture_x * texture->width);
	xy[1] = (int)m->window->height / 2 - h / 2 + ((m->dir_y - M_PI / 2) * 1000);
	fill_color(0, xy[1], xy, m);
	i = -1;
	while (++i <= h)
	{
		if (xy[1] >= 0 && xy[1] < (int)m->window->height)
		{
			coor_px[1] = (i * texture->width / h) + plus;
			check_coor(texture, coor_px);
			mlx_put_pixel(m->window, xy[0], xy[1],
				get_color(m, ray, coor_px, texture));
		}
		xy[1]++;
	}
	fill_color(xy[1], m->window->height, xy, m);
}
