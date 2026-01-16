/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_map.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 13:21:21 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/19 15:59:33 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	get_identifier(t_map *map, char *file_content, int i)
{
	if (ft_strncmp("NO ", &file_content[i], 3) == 0
		|| ft_strncmp("SO ", &file_content[i], 3) == 0
		|| ft_strncmp("WE ", &file_content[i], 3) == 0
		|| ft_strncmp("EA ", &file_content[i], 3) == 0
		|| ft_strncmp("DOOR ", &file_content[i], 5) == 0)
		get_map_texture(map, &file_content[i]);
	else if (ft_strncmp("F ", &file_content[i], 2) == 0
		|| ft_strncmp("C ", &file_content[i], 2) == 0)
		get_map_color(map, &file_content[i]);
	else
		return_error("Invalid map: unrecognized identifier", map);
}

static int	get_map_data(t_map *map, char *file_content)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (file_content[i] != '\0')
	{
		while (file_content[i] == '\n')
			i++;
		if (file_content[i] < 'A' || file_content[i] > 'Z')
			break ;
		get_identifier(map, file_content, i);
		count++;
		while (file_content[i] != '\n' && file_content[i] != '\0')
			i++;
	}
	if (count < 6)
		return_error("Invalid map: problem in map elements", map);
	return (i);
}

static void	get_map_size(t_map *map, char *file_content)
{
	int	i;
	int	w;
	int	h;
	int	start_h;

	start_h = -1;
	i = 0;
	h = 0;
	while (file_content[i] != '\0')
	{
		w = 0;
		while (file_content[i] != '\n' && file_content[i] != '\0')
		{
			i++;
			w++;
		}
		map->w = ft_max(w, map->w);
		h++;
		if (w > 0 && start_h == -1)
			start_h = h;
		if (file_content[i] != '\0')
			i++;
	}
	map->h = ft_max(h - start_h + 1, 0);
}

static t_map	*init_map(char *content)
{
	t_map	*map;

	map = malloc(sizeof(t_map));
	if (!map)
		return (free(content), return_error("Allocation failure", NULL), NULL);
	map->mlx = NULL;
	map->window = NULL;
	map->text_n = NULL;
	map->text_s = NULL;
	map->text_e = NULL;
	map->text_w = NULL;
	map->text_door = NULL;
	map->tiles = NULL;
	map->dir_x = -1;
	map->dir_y = M_PI / 2;
	map->w = 0;
	map->h = 0;
	map->color_f = -1;
	map->color_c = -1;
	map->stage = 0;
	map->file_content = content;
	return (map);
}

t_map	*get_map(char *file_content)
{
	t_map	*map;
	int		i;

	map = init_map(file_content);
	i = get_map_data(map, file_content);
	get_map_size(map, &file_content[i]);
	get_map_tiles(map, &file_content[i]);
	free(map->file_content);
	map->file_content = NULL;
	map->mlx = mlx_init(1920, 1080, "Cub3D", true);
	if (!map->mlx)
		return_error("MLX initialization error", map);
	map->window = mlx_new_image(map->mlx, map->mlx->width, map->mlx->height);
	if (!map->window || mlx_image_to_window(map->mlx, map->window, 0, 0) < 0)
		return_error("Image initialization error", map);
	return (map);
}
