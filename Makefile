# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/07 10:51:21 by abonnet           #+#    #+#              #
#    Updated: 2025/03/20 09:41:58 by abonnet          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

MAKEFLAGS	+=	--no-print-directory

CC			=	cc
FLAGS		=	-Wall -Wextra -Werror -g3
RM			=	rm -f
RM_DIR		=	rm -rf
MK_DIR		=	mkdir -p

OBJS_DIR	=	objs

LIBFT		=	./libft/libft.a

MLX			=	./MLX42/build/libmlx42.a
MLX_FLAGS	= 	-Iinclude -ldl -lglfw -pthread -lm

NAME		=	cub3D
SRCS		=	cub3d.c				get_map.c			get_map_tiles.c		\
				get_map_colors.c	get_map_textures.c	loop.c				\
				events.c			events_cam.c		events_move.c		\
				display_walls.c		display_map.c		display_line.c		\
				exit.c
OBJS		=	$(SRCS:%.c=$(OBJS_DIR)/%.o)

all: $(NAME)

bonus: all

$(OBJS_DIR)/%.o: %.c
	@$(MK_DIR) $(OBJS_DIR)
	@$(CC) $(FLAGS) -c $< -o $@

$(LIBFT):
	@echo "Compiling libft..."
	@make -C libft

$(MLX):
	@echo "Compiling minilibx..."
	@git clone https://github.com/codam-coding-college/MLX42.git > /dev/null 2>&1; \
	cd ./MLX42; \
	cmake -B build > /dev/null 2>&1; \
	cmake --build build -j4 > /dev/null 2>&1

$(NAME): $(MLX) $(OBJS) $(LIBFT)
	@echo "Compiling Cub3D..."
	@$(CC) $(FLAGS) $(OBJS) $(MLX) $(MLX_FLAGS) $(LIBFT) -o $(NAME)

clean:
	@echo "Removing object files..."
	@make fclean -C libft
	@$(RM) $(OBJS)
	@$(RM_DIR) $(OBJS_DIR)
	@$(RM_DIR) MLX42

fclean: clean
	@echo "Removing cub3D..."
	@$(RM) $(NAME)

re: fclean all

.PHONY:
	all clean fclean re
