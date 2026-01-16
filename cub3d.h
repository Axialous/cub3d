/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 11:40:38 by abonnet           #+#    #+#             */
/*   Updated: 2025/09/21 01:33:09 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define SPEED 0.1
# define SENSITIVITY 0.03
# define FOV 2

# define TILE_VOID -1
# define TILE_FLOOR 0
# define TILE_WALL 1
# define TILE_CLOSE_DOOR 2
# define TILE_OPEN_DOOR 3

# define TILE_SIZE 16

# include "libft/libft.h"
# include "MLX42/include/MLX42/MLX42.h"
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <math.h>

typedef struct s_map
{
	mlx_t			*mlx;
	mlx_image_t		*window;

	double			pos_x;
	double			pos_y;
	double			dir_x;
	double			dir_y;

	int				w;
	int				h;
	int				**tiles;

	mlx_texture_t	*text_n;
	mlx_texture_t	*text_s;
	mlx_texture_t	*text_e;
	mlx_texture_t	*text_w;
	mlx_texture_t	*text_door;
	int				color_f;
	int				color_c;

	int				stage;
	char			*file_content;
}	t_map;

typedef struct s_ray
{
	int		map_x;
	int		map_y;
	double	step_x;
	double	step_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	side_dist_x;
	double	side_dist_y;
	double	ray_dir_x;
	double	ray_dir_y;
	int		side;
	double	texture_x;
	double	dist;
}	t_ray;

t_map	*get_map(char *file_content);
void	get_map_tiles(t_map *map, char *file_content);
void	get_map_color(t_map *map, char *line);
void	get_map_texture(t_map *map, char *line);

void	hook_loop(void *params);
void	hook_mouse(double x, double y, void *params);
void	hook_actions(t_map *map);
void	hook_events(t_map *map);
void	cam_events(t_map *map);
void	move_events(t_map *map);

void	display_walls(t_map *map);
void	display_map(t_map *map);
void	draw_line(t_map *map, t_ray *ray, int xy[2], int h);

int		is_space(char c);

void	return_error(char *error, t_map *map);
void	free_map(t_map *map);

#endif
