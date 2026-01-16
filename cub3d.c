/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 11:22:03 by abonnet           #+#    #+#             */
/*   Updated: 2025/03/20 09:41:42 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	arg_verification(int ac, char *av[])
{
	if (ac < 2)
		return_error("Too few arguments", NULL);
	if (ac > 2)
		return_error("Too many arguments", NULL);
	if (ft_strcmp(".cub", &av[1][ft_strlen(av[1]) - 4]) != 0
		|| ft_strlen(av[1]) < 5)
		return_error("Wrong map file format", NULL);
}

char	*read_file(char *file)
{
	char	*content;
	char	*line;
	char	*tmp;
	int		fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		return_error("Map file not found", NULL);
	content = get_next_line(fd);
	line = get_next_line(fd);
	while (line != NULL && content != NULL)
	{
		tmp = ft_strjoin(content, line);
		if (!tmp)
		{
			free(content);
			free(line);
			return_error("Allocation failure", NULL);
		}
		free(content);
		content = tmp;
		free(line);
		line = get_next_line(fd);
	}
	return (close(fd), content);
}

int	main(int ac, char *av[])
{
	char	*file_content;
	t_map	*map;

	arg_verification(ac, av);
	file_content = read_file(av[1]);
	map = get_map(file_content);
	mlx_set_cursor_mode(map->mlx, MLX_MOUSE_HIDDEN);
	mlx_set_mouse_pos(map->mlx, map->mlx->width / 2, map->mlx->height / 2);
	mlx_loop_hook(map->mlx, hook_loop, map);
	mlx_cursor_hook(map->mlx, hook_mouse, map);
	mlx_loop(map->mlx);
	free_map(map);
	exit(0);
}
