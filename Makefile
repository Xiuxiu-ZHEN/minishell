# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: naastrak <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/14 18:58:32 by naastrak          #+#    #+#              #
#    Updated: 2025/10/14 18:59:33 by naastrak         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        := minishell

CC          := gcc
CFLAGS      := -Wall -Wextra -Werror -g

INCDIR      := .
SRCDIR      := src
OBJDIR      := obj
LIBFTDIR    := libft

SRC         := $(shell find $(SRCDIR) -type f -name "*.c")
OBJ         := $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

GREEN   := \033[0;32m
YELLOW  := \033[0;33m
RED     := \033[0;31m
RESET   := \033[0m

all: $(NAME)

$(NAME): $(OBJ) $(LIBFTDIR)/libft.a
	@$(CC) $(CFLAGS) -I$(INCDIR) -I$(LIBFTDIR) $(OBJ) -L$(LIBFTDIR) -lft -lreadline -o $(NAME)
	@echo "$(GREEN)[OK]$(RESET) Built $(NAME)"

$(LIBFTDIR)/libft.a:
	@$(MAKE) -C $(LIBFTDIR)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I$(INCDIR) -I$(LIBFTDIR) -c $< -o $@
	@echo "$(YELLOW)[CC]$(RESET) $<"

$(OBJDIR):
	@mkdir -p $(OBJDIR)

clean:
	@rm -rf $(OBJDIR)
	@$(MAKE) -C $(LIBFTDIR) clean
	@echo "$(RED)[CLEAN]$(RESET) Objects removed"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFTDIR) fclean || true
	@echo "$(RED)[FCLEAN]$(RESET) Executable removed"

re: fclean all

.PHONY: all clean fclean re
