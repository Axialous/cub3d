# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/10/14 13:02:20 by abonnet           #+#    #+#              #
#    Updated: 2025/03/10 11:06:07 by abonnet          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


CC			=	cc
AR			=	ar -rcs
RM			=	rm -rf
FLAGS		=	-Wall -Wextra -Werror

OBJS_DIR	=	objs

NAME		=	libft.a
SRCS		=	ft_atoi.c			ft_bzero.c			ft_calloc.c			\
				ft_freetab.c		ft_isalnum.c		ft_isalpha.c		\
				ft_isascii.c		ft_isblank.c		ft_isdigit.c		\
				ft_isprint.c		ft_itoa.c			ft_lstadd_back.c	\
				ft_lstadd_front.c	ft_lstclear.c		ft_lstdelone.c		\
				ft_lstget.c			ft_lstiter.c		ft_lstlast.c		\
				ft_lstmap.c			ft_lstnew.c			ft_lstsize.c		\
				ft_max.c			ft_memchr.c			ft_memcmp.c			\
				ft_memcpy.c			ft_memmove.c		ft_memset.c			\
				ft_min.c			ft_putchar_fd.c		ft_putendl_fd.c		\
				ft_putnbr_fd.c		ft_putptr_fd.c		ft_putstr_fd.c		\
				ft_putuns_base_fd.c	ft_putuns_fd.c		ft_split.c			\
				ft_strchr.c			ft_strcmp.c			ft_strcpy.c			\
				ft_strdup.c			ft_striteri.c		ft_strjoin.c		\
				ft_strjoinsep.c		ft_strlcat.c		ft_strlcpy.c		\
				ft_strlen.c			ft_strmapi.c		ft_strncmp.c		\
				ft_strnstr.c		ft_strrchr.c		ft_strtrim.c		\
				ft_substr.c			ft_tablen.c			ft_tolower.c		\
				ft_toupper.c		get_next_line.c
OBJS		=	$(SRCS:%.c=$(OBJS_DIR)/%.o)

all: $(NAME)

$(OBJS_DIR)/%.o: %.c
	@mkdir -p $(OBJS_DIR)
	@$(CC) $(FLAGS) -c $< -o $@

$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS)

clean:
	@$(RM) $(OBJS_DIR)

fclean: clean
	@$(RM) $(NAME)

re: fclean all


.PHONY:
	all clean fclean re
