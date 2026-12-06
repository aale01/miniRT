# **************************************************************************** #
#                                   MINIRT                                     #
# **************************************************************************** #

NAME		:= miniRT

# ------------------------------- Compilatore -------------------------------- #

CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror -g -gdwarf-4
DEPFLAGS	= -MMD -MP

MAKEFLAGS	+= --no-print-directory -s

# --------------------------------- Colori ----------------------------------- #

GREEN		:= \033[32m
RED			:= \033[31m
CYAN		:= \033[36m
YELLOW		:= \033[33m
BOLD		:= \033[1m
RESET		:= \033[0m

# --------------------------------- Libft ------------------------------------ #

LIBFT_DIR	:= libft
LIBFT_LIB	:= $(LIBFT_DIR)/libft.a
LIBFT_INC	:= -I$(LIBFT_DIR)

# -------------------------------- MiniLibX ---------------------------------- #

MLX_DIR		:= mlx_linux
MLX_LIB		:= $(MLX_DIR)/libmlx_Linux.a
MLX_FLAGS	:= -lXext -lX11 -lm -lz
MLX_INC		:= -I/usr/include -I$(MLX_DIR)

# ------------------------------- Sorgenti ----------------------------------- #

SRCSDIR		:= src
INCDIR		:= inc
OBJDIR		:= $(SRCSDIR)/obj

CORE_SRCS	:= main.c			\
#			   init_scene.c		\
#			   free_memory.c	\
#			   error.c

PARSE_SRCS	:= parse/parse_scene.c		\
			   parse/read_scene_utils.c	\
			   parse/parse_element.c	\
			   parse/parse_object.c		\
			   parse/parse_numbers.c	\
			   parse/parse_values.c		\
			   parse/parse_utils.c	\
			   parse/scene_utils.c		\
#			   parse/validate_utils.c

VEC_SRCS	:= vec/vec_basic.c		\
			   vec/vec_products.c	\
			   vec/vec_rotate.c		\
#			   vec/vec_utils.c

CAMERA_SRCS	:= camera/init_camera.c	\
			   camera/get_ray.c

INTER_SRCS	:= intersect/intersect.c		\
			   intersect/normal.c			\
			   intersect/sphere.c			\
			   intersect/plane.c			\
			   intersect/cylinder.c			\
			   intersect/cylinder_body.c

LIGHT_SRCS	:= light/lighting.c	\
#			   light/shadow.c	\
#			   light/color.c

RENDER_SRCS	:= render/window.c		\
			   render/events.c		\
			   render/keyboard_events.c		\
			   render/mouse_drag.c	\
			   render/mouse_rotate.c	\
			   render/mouse_events.c	\
			   render/camera_controls.c	\
			   render/object_controls.c	\
			   render/render.c		\
			   render/render_preview.c	\
			   render/help_menu.c	\
			   render/color_utils.c	\
#			   render/mlx_utils.c	\

#UTILS_SRCS	:= utils/color_utils.c		\
#			   utils/scene_utils.c		\
#			   utils/read_scene_utils.c	\

SRCS		:= $(CORE_SRCS) $(PARSE_SRCS) $(VEC_SRCS) $(CAMERA_SRCS) \
			   $(INTER_SRCS) $(LIGHT_SRCS) $(RENDER_SRCS) $(UTILS_SRCS)
OBJS		:= $(addprefix $(OBJDIR)/, $(SRCS:.c=.o))
DEPS		:= $(OBJS:.o=.d)

INCLUDES	:= -I$(INCDIR) $(LIBFT_INC) $(MLX_INC)

# ---------------------------- Barra di progresso ---------------------------- #

TOTAL		:= $(words $(OBJS))
BAR_WIDTH	:= 30

# --------------------------------- Regole ----------------------------------- #

all: $(NAME)

$(NAME): $(LIBFT_LIB) $(MLX_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT_LIB) $(MLX_LIB) $(MLX_FLAGS) -o $@
	printf "\n\n\n"
	printf "$(CYAN)$(BOLD)"
	printf '%s\n' "███╗   ███╗██╗███╗   ██╗██╗██████╗ ████████╗"
	printf '%s\n' "████╗ ████║██║████╗  ██║██║██╔══██╗╚══██╔══╝"
	printf '%s\n' "██╔████╔██║██║██╔██╗ ██║██║██████╔╝   ██║   "
	printf '%s\n' "██║╚██╔╝██║██║██║╚██╗██║██║██╔══██╗   ██║   "
	printf '%s\n' "██║ ╚═╝ ██║██║██║ ╚████║██║██║  ██║   ██║   "
	printf '%s\n' "╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝   ╚═╝   "
	printf "$(RESET)\n"
	printf "$(GREEN)$(BOLD)  ✔ $(NAME) compiled!$(RESET)\n\n"

# Libft e MiniLibX vengono compilate solo se mancano
$(LIBFT_LIB):
	printf "\n$(YELLOW)Building Libft...$(RESET)\n"
	$(MAKE) -C $(LIBFT_DIR)

$(MLX_LIB):
	printf "\n$(YELLOW)Building MiniLibX...$(RESET)\n"
	$(MAKE) -C $(MLX_DIR) > /dev/null 2>&1
	printf "$(GREEN)MiniLibX archive created!$(RESET)\n\n"

$(OBJDIR)/%.o: $(SRCSDIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@
	done=$$(ls $(OBJS) 2>/dev/null | wc -l); \
	pct=$$((done * 100 / $(TOTAL))); \
	fill=$$((done * $(BAR_WIDTH) / $(TOTAL))); \
	printf "\r$(CYAN)[$(NAME)]$(RESET) $(GREEN)"; \
	i=0; while [ $$i -lt $$fill ]; do printf "█"; i=$$((i + 1)); done; \
	printf "$(RESET)"; \
	while [ $$i -lt $(BAR_WIDTH) ]; do printf "░"; i=$$((i + 1)); done; \
	printf " %3d%% " $$pct; \
	if [ $$pct -lt 100 ]; then printf "%-28.28s" "$(notdir $<)"; fi; \
	printf "\033[K"

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean > /dev/null 2>&1
	rm -rf $(OBJS) $(DEPS)
	printf "$(RED)$(NAME) objects deleted!$(RESET)\n"

fclean:
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(MLX_DIR) clean > /dev/null 2>&1
	rm -rf $(NAME) $(OBJDIR)
	printf "$(RED)$(NAME) and objects deleted!$(RESET)\n"

re: fclean all

bonus: all

-include $(DEPS)

.PHONY: all clean fclean re bonus
