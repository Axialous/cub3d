/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: epasseri <epasseri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 13:35:54 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/17 11:46:54 by epasseri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_map(t_map *map)
{
	int	y;

	if (map->mlx != NULL)
		mlx_terminate(map->mlx);
	if (map->text_n != NULL)
		mlx_delete_texture(map->text_n);
	if (map->text_s != NULL)
		mlx_delete_texture(map->text_s);
	if (map->text_e != NULL)
		mlx_delete_texture(map->text_e);
	if (map->text_w != NULL)
		mlx_delete_texture(map->text_w);
	if (map->text_door != NULL)
		mlx_delete_texture(map->text_door);
	if (map->tiles)
	{
		y = 0;
		while (y < map->h && map->tiles[y] != NULL)
			free(map->tiles[y++]);
		free(map->tiles);
	}
	if (map->file_content)
		free(map->file_content);
	free(map);
}

void	return_error(char *error, t_map *map)
{
	if (map)
		free_map(map);
	ft_putstr_fd("Error\n\e[31m", 2);
	ft_putstr_fd(error, 2);
	ft_putstr_fd("\e[0m\n", 2);
	exit(1);
}
