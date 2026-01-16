/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_map_textures.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 10:09:34 by epasseri          #+#    #+#             */
/*   Updated: 2025/03/20 09:32:46 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_space(char c)
{
	if (c == ' ' || c == '\t')
		return (1);
	return (0);
}

static mlx_texture_t	*get_texture(t_map *map, char *path)
{
	mlx_texture_t	*texture;
	int				fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return_error("Invalid map: invalid texture path", map);
	close (fd);
	texture = mlx_load_png(path);
	free(path);
	if (!texture)
		return_error("Invalid map: invalid texture path", map);
	if (texture->height != texture->width
		&& texture->height != texture->width * 8)
	{
		mlx_delete_texture(texture);
		return_error("Invalid texture: is not square", map);
	}
	return (texture);
}

static mlx_texture_t	*get_text_path(t_map *map, char *line)
{
	int				i;
	int				len;
	char			*path;

	while (is_space(*line))
		line++;
	i = 0;
	while (line[i] != '\0' && !ft_isblank(line[i]))
		i++;
	len = i;
	while (is_space(line[i]))
		i++;
	if (line[i] != '\n' && line[i] != '\0')
		return_error("Invalid map: invalid texture", map);
	path = ft_substr(line, 0, len);
	if (!path)
		return_error("Allocation error", map);
	return (get_texture(map, path));
}

void	get_walls_texture(t_map *map, char *line)
{
	if (ft_strncmp("NO ", line, 3) == 0)
	{
		if (map->text_n != NULL)
			return_error("Invalid map: duplicate texture", map);
		map->text_n = get_text_path(map, &line[2]);
	}
	else if (ft_strncmp("SO ", line, 3) == 0)
	{
		if (map->text_s != NULL)
			return_error("Invalid map: duplicate texture", map);
		map->text_s = get_text_path(map, &line[2]);
	}
	else if (ft_strncmp("WE ", line, 3) == 0)
	{
		if (map->text_w != NULL)
			return_error("Invalid map: duplicate texture", map);
		map->text_w = get_text_path(map, &line[2]);
	}
	else if (ft_strncmp("EA ", line, 3) == 0)
	{
		if (map->text_e != NULL)
			return_error("Invalid map: duplicate texture", map);
		map->text_e = get_text_path(map, &line[2]);
	}
}

void	get_map_texture(t_map *map, char *line)
{
	if (ft_strncmp("DOOR ", line, 5) == 0)
	{
		if (map->text_door != NULL)
			return_error("Invalid map: duplicate door texture", map);
		map->text_door = get_text_path(map, &line[5]);
	}
	else
		get_walls_texture(map, line);
}
