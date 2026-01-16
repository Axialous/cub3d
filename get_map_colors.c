/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_map_colors.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 10:20:44 by epasseri          #+#    #+#             */
/*   Updated: 2025/03/12 14:59:06 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	atoi_rgb(char **line)
{
	int	nb;
	int	count;

	nb = 0;
	count = 0;
	while (**line >= '0' && **line <= '9')
	{
		nb = nb * 10 + (**line - '0');
		(*line)++;
		count++;
	}
	if (nb < 0 || nb > 255 || count == 0)
		return (-1);
	return (nb);
}

static void	check_color(t_map *map, char *line, int rgb[3])
{
	line++;
	while (is_space(*line))
		line++;
	rgb[0] = atoi_rgb(&line);
	if (rgb[0] == -1 || *line != ',')
		return_error("Invalid map: invalid color", map);
	line++;
	rgb[1] = atoi_rgb(&line);
	if (rgb[1] == -1 || *line != ',')
		return_error("Invalid map: invalid color", map);
	line++;
	rgb[2] = atoi_rgb(&line);
	if (rgb[2] == -1)
		return_error("Invalid map: invalid color", map);
	while (is_space(*line))
		line++;
	if (*line != '\n' && *line != '\0')
		return_error("Invalid map: invalid color", map);
}

void	get_map_color(t_map *map, char *line)
{
	int		rgb[3];
	char	type;

	type = line[0];
	if ((type == 'C' && map->color_c != -1)
		|| (type == 'F' && map->color_f != -1))
		return_error("Invalid map: duplicate color", map);
	check_color(map, line, rgb);
	if (type == 'C')
	{
		map->color_c = (rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8) | 0xff;
	}
	else if (type == 'F')
	{
		map->color_f = (rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8) | 0xff;
	}
}
