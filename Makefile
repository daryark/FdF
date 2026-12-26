include extras/ascii_art.sh
include extras/colors.sh

.DEFAULT_GOAL := all

NAME = fdf
CC = gcc
CC_FLAGS = -Wall -Wextra -Werror -O3 -g -MMD -MP
LIBFT_F = libft
LIBFT_GIT = https://github.com/daryark/libft.git
MAPS_F = maps
MAPS_URL = https://cdn.intra.42.fr/document/document/26195/maps.zip

UNAME := $(shell uname -s)
ifeq ($(UNAME),Darwin)
  CPPFLAGS += -DOSX
  MLX_F = mlx-osx
  MLX_BUILD_FILE = Makefile
  MLX_URL = https://cdn.intra.42.fr/document/document/21666/minilibx_macos_sierra_20161017.tgz
  MLX_LIBS = -framework OpenGL -framework AppKit
else
  CPPFLAGS += -DLINUX
  CC_FLAGS += -std=gnu17
  MLX_F = mlx-linux
  MLX_BUILD_FILE = Makefile.mk
  MLX_REV = 631522758909f9f9e0bb0a97e4872e4b3ce38ed0
  MLX_URL = https://raw.githubusercontent.com/daryark/mlx-linux/$(MLX_REV)/minilibx-linux.tgz
  MLX_LIBS = -lXext -lX11 -lbsd -lm

  X11_PREFIX ?= $(wildcard $(MLX_F)/.x11)
  X11_INCLUDE = $(if $(X11_PREFIX),$(abspath $(X11_PREFIX)/include),/usr/include)
  MLX_MAKE_FLAGS = -f $(MLX_BUILD_FILE) INC="$(X11_INCLUDE)" IFLAGS=-std=gnu17
  ifneq ($(X11_PREFIX),)
    CPPFLAGS += -I"$(X11_INCLUDE)"
    LDFLAGS += -L"$(X11_PREFIX)/lib"
  endif
endif

MLX_LIB = $(MLX_F)/libmlx.a
LIBFT_LIB = $(LIBFT_F)/libft.a

SRC =	main.c \
		map.c utils.c set_val.c px_position.c center.c error.c clean.c isometric.c \
		window.c draw_line_algorithm.c menu.c \
		hooks.c events.c event_act.c safe_check.c sub_event.c mouse_events.c \
		print_map_helper.c

SRC_F = src/
OBJ_F = obj/
OBJ = $(addprefix $(OBJ_F),$(SRC:.c=.o))
VPATH = $(SRC_F) $(SRC_F)utils/ $(SRC_F)move/ $(SRC_F)draw/

.SILENT:
all: $(NAME)

$(NAME): $(OBJ) $(MLX_LIB) $(LIBFT_LIB)
	$(CC) $(LDFLAGS) -o $@ $^ $(MLX_LIBS) $(LDLIBS)
	printf '%b\n' "$(GREEN)$$ASCII_ART\n\n———————————————✣ FDF COMPILED ✣————————————\n$(RE)"

$(OBJ_F)%.o: %.c Makefile | $(MLX_F)/$(MLX_BUILD_FILE) $(LIBFT_F)/Makefile
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CC_FLAGS) $(CFLAGS) -o $@ -c $<
	printf '%b' "$(GREEN). $(RE)"

-include $(OBJ:.o=.d)

$(MLX_LIB): $(MLX_F)/$(MLX_BUILD_FILE) $(wildcard $(MLX_F)/*.c)
	$(MAKE) -C $(MLX_F) $(MLX_MAKE_FLAGS) all

$(LIBFT_LIB): FORCE | $(LIBFT_F)/Makefile
	$(MAKE) -C $(LIBFT_F)

clean:
	rm -rf $(OBJ_F)
	if [ -f "$(LIBFT_F)/Makefile" ]; then $(MAKE) -C $(LIBFT_F) fclean; fi
	if [ -f "$(MLX_F)/$(MLX_BUILD_FILE)" ]; then \
		$(MAKE) -C $(MLX_F) $(MLX_MAKE_FLAGS) clean; \
	fi
	printf '%b\n' "$(YELLOW)\n CLEAN FDF\t\t🧹✨$(RE)"

fclean: clean
	rm -f $(NAME)
	printf '%b\n' "$(YELLOW)FCLEAN FDF\t\t🧹✨\n$(RE)"

re: fclean
	$(MAKE) all

install: $(LIBFT_LIB) $(MLX_LIB)

run: $(NAME)
	./$(NAME) extras/pyramide.fdf

jul: $(NAME) $(MAPS_F)
	./$(NAME) $(MAPS_F)/julia.fdf

mlx: $(MLX_LIB)

$(LIBFT_F)/Makefile:
	git clone "$(LIBFT_GIT)" "$(LIBFT_F)"

$(MLX_F)/$(MLX_BUILD_FILE):
	@set -e; \
	if [ -e "$(MLX_F)" ]; then \
		printf '%s\n' "Missing $@. Move the incomplete $(MLX_F) directory and retry." >&2; \
		exit 1; \
	fi; \
	tmp=$$(mktemp -d ./.mlx.XXXXXX); \
	trap 'rm -rf "$$tmp"' EXIT; \
	curl -fLSs "$(MLX_URL)" -o "$$tmp/minilibx.tgz"; \
	mkdir "$$tmp/src"; \
	tar -xzf "$$tmp/minilibx.tgz" \
		--exclude='*/.git' --strip-components=1 -C "$$tmp/src"; \
	test -f "$$tmp/src/mlx.h" && test -f "$$tmp/src/$(MLX_BUILD_FILE)" || { \
		printf '%s\n' "The MiniLibX archive does not contain mlx.h and $(MLX_BUILD_FILE)." >&2; \
		exit 1; \
	}; \
	mv "$$tmp/src" "$(MLX_F)"

$(MAPS_F):
	set -e; \
	tmp=$$(mktemp -d ./.maps.XXXXXX); \
	trap 'rm -rf "$$tmp"' EXIT; \
	curl -fLSs "$(MAPS_URL)" -o "$$tmp/maps.zip"; \
	unzip -qq "$$tmp/maps.zip" -d "$$tmp"; \
	mv "$$tmp/test_maps" "$@"

.PHONY: all clean fclean re install run jul mlx FORCE
