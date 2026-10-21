NAME = libft.a

AR = ar crs

CC = cc
CFLAGS = -g -Wall -Wextra -Werror

MAKEFLAGS += -s

SRCS =	ft_atoi.c			\
		ft_bzero.c			\
		ft_calloc.c			\
		ft_isalnum.c		\
		ft_isalpha.c		\
		ft_isascii.c		\
		ft_isdigit.c		\
		ft_isprint.c		\
		ft_itoa.c			\
		ft_memchr.c			\
		ft_memcmp.c			\
		ft_memcpy.c			\
		ft_memmove.c		\
		ft_memset.c			\
		ft_putchar_fd.c		\
		ft_putendl_fd.c		\
		ft_putnbr_fd.c		\
		ft_putstr_fd.c		\
		ft_split.c			\
		ft_strchr.c			\
		ft_strdup.c			\
		ft_striteri.c		\
		ft_strjoin.c		\
		ft_strlcat.c		\
		ft_strlcpy.c		\
		ft_strlen.c			\
		ft_strmapi.c		\
		ft_strncmp.c		\
		ft_strnstr.c		\
		ft_strtrim.c		\
		ft_strrchr.c		\
		ft_substr.c			\
		ft_tolower.c		\
		ft_toupper.c		\
		ft_lstadd_back.c	\
		ft_lstadd_front.c	\
		ft_lstclear.c		\
		ft_lstdelone.c		\
		ft_lstiter.c		\
		ft_lstlast.c		\
		ft_lstmap.c			\
		ft_lstnew.c			\
		ft_lstsize.c		\

OBJDIR = obj
OBJS = $(SRCS:%.c=$(OBJDIR)/%.o)

PRINTFDIR = ft_printf

FT_PRINTF_SRCS =	ft_printf/ft_abs.c			\
					ft_printf/ft_arg_char.c		\
					ft_printf/ft_arg_hexa.c		\
					ft_printf/ft_arg_int.c		\
					ft_printf/ft_arg_ptr.c		\
					ft_printf/ft_arg_str.c		\
					ft_printf/ft_arg_uint.c		\
					ft_printf/ft_atoi_size.c	\
					ft_printf/ft_max.c			\
					ft_printf/ft_printf.c		\
					ft_printf/ft_printf_utils.c	\
					ft_printf/ft_putnbr_base.c	\
					ft_printf/ft_putnchar.c		\
					ft_printf/ft_putposnbr.c	\
					ft_printf/ft_search.c		\
					ft_printf/ft_strnchr.c		\

FT_PRINTF_OBJS = $(FT_PRINTF_SRCS:$(PRINTFDIR)/%.c=$(PRINTFDIR)/$(OBJDIR)/%.o)

TOTAL = $(words $(SRCS) $(FT_PRINTF_SRCS))
BAR_WIDTH = 30

GREEN = \033[32m
RED = \033[31m
CYAN = \033[36m
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS) $(FT_PRINTF_OBJS)
	$(AR) $@ $^
	printf "\n$(GREEN)Libft archive created!$(RESET)\n"

define PROGRESS
	@done=$$(find $(OBJDIR) $(PRINTFDIR)/$(OBJDIR) -type f -name '*.o' 2>/dev/null | wc -l); \
	pct=$$((done * 100 / $(TOTAL))); \
	fill=$$((done * $(BAR_WIDTH) / $(TOTAL))); \
	printf "\r$(CYAN)[$(NAME)]$(RESET) $(GREEN)"; \
	i=0; while [ $$i -lt $$fill ]; do printf "█"; i=$$((i + 1)); done; \
	printf "$(RESET)"; \
	while [ $$i -lt $(BAR_WIDTH) ]; do printf "░"; i=$$((i + 1)); done; \
	printf " %3d%% " $$pct; \
	if [ $$pct -lt 100 ]; then printf "%-28.28s" "$(notdir $<)"; fi; \
	printf "\033[K"
endef

$(OBJDIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@
	$(PROGRESS)

$(PRINTFDIR)/$(OBJDIR)/%.o: $(PRINTFDIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
	$(PROGRESS)

clean:
	rm -rf $(OBJDIR) $(PRINTFDIR)/$(OBJDIR)
	printf "$(RED)$(NAME) objects deleted!$(RESET)\n"

fclean:
	rm -rf $(NAME)
	rm -rf $(OBJDIR) $(PRINTFDIR)/$(OBJDIR)
	printf "$(RED)$(NAME) and objects deleted!$(RESET)\n"

re: fclean all

.PHONY: all clean fclean re