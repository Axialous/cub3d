/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_map_tiles.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 13:21:21 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/19 13:21:43 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	check_map_validity(t_map *map)
{
	int	x;
	int	y;

	y = -1;
	while (++y < map->h)
	{
		x = -1;
		while (++x < map->w)
		{
			if (map->tiles[y][x] == TILE_FLOOR
				|| map->tiles[y][x] == TILE_OPEN_DOOR
				|| map->tiles[y][x] == TILE_CLOSE_DOOR)
			{
				if ((x == 0 || map->tiles[y][x - 1] == TILE_VOID)
					|| (x == map->w - 1 || map->tiles[y][x + 1] == TILE_VOID)
					|| (y == 0 || map->tiles[y - 1][x] == TILE_VOID)
					|| (y == map->h - 1 || map->tiles[y + 1][x] == TILE_VOID))
					return_error("Invalid map: unenclosed area", map);
			}
		}
	}
	if (map->dir_x == -1)
		return_error("Invalid map: no player", map);
}

static void	check_map_start(t_map *map, char *file_content, int *i)
{
	if (map->dir_x != -1)
		return_error("Invalid map: more than one player", map);
	if (file_content[*i] == 'N')
		map->dir_x = 0;
	else if (file_content[*i] == 'E')
		map->dir_x = M_PI * 0.5;
	else if (file_content[*i] == 'S')
		map->dir_x = M_PI;
	else if (file_content[*i] == 'W')
		map->dir_x = M_PI * 1.5;
}

static void	check_tiles(t_map *map, char *file_content, int *i, int xy[2])
{
	if (file_content[*i] == ' ')
		map->tiles[xy[1]][xy[0]] = TILE_VOID;
	else if (file_content[*i] == '1')
		map->tiles[xy[1]][xy[0]] = TILE_WALL;
	else if (file_content[*i] == 'D')
	{
		if (!map->text_door)
			return_error("Invalid map: no door texture", NULL);
		map->tiles[xy[1]][xy[0]] = TILE_CLOSE_DOOR;
	}
	else if (file_content[*i] == 'O')
	{
		if (!map->text_door)
			return_error("Invalid map: no door texture", NULL);
		map->tiles[xy[1]][xy[0]] = TILE_OPEN_DOOR;
	}
	else if (ft_strchr("0NESW", file_content[*i]))
		map->tiles[xy[1]][xy[0]] = TILE_FLOOR;
	else
		return_error("Invalid map: forbidden character", map);
}

static void	check_map_tile(t_map *map, char *file_content, int *i, int y)
{
	int	xy[2];

	xy[0] = -1;
	xy[1] = y;
	while (++xy[0] < map->w && file_content[*i] != '\n'
		&& file_content[*i] != '\0')
	{
		check_tiles(map, file_content, i, xy);
		if (ft_strchr("NESW", file_content[*i]))
		{
			check_map_start(map, file_content, i);
			map->pos_x = xy[0] + 0.5;
			map->pos_y = xy[1] + 0.5;
		}
		(*i)++;
	}
	if (file_content[*i] == '\n')
		(*i)++;
}

void	get_map_tiles(t_map *map, char *file_content)
{
	int	i;
	int	x;
	int	y;

	map->tiles = malloc(sizeof(int *) * map->h);
	if (!map->tiles)
		return_error("Allocation failure", map);
	i = 0;
	while (file_content[i] == '\n')
		i++;
	y = -1;
	while (++y < map->h)
		map->tiles[y] = NULL;
	y = -1;
	while (++y < map->h)
	{
		map->tiles[y] = malloc(sizeof(int) * map->w);
		if (!map->tiles[y])
			return_error("Allocation failure", map);
		x = -1;
		while (++x < map->w)
			map->tiles[y][x] = TILE_VOID;
		check_map_tile(map, file_content, &i, y);
	}
	check_map_validity(map);
}
