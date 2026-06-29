NAME = so_long

# Dossiers des sous-projets
LIBFT_DIR = libft2
MINILIBX_DIR = minilibx-linux
MLX_REPO = https://github.com/42paris/minilibx-linux.git

# Dossiers personnalisés
SRC_DIR = SRC
MAP_DIR = $(SRC_DIR)/Map
OBJ_DIR = executable
INCL_DIR = INCL

# Commandes et options de compilation
CC = cc
CFLAGS = -Wall -Wextra -Werror
MLX_FLAGS = -lX11 -lXext -lm

# Fichiers sources
MAP_SRCS = map_checker.c map_checker2.c way_finder.c map_init.c print_msg.c
MAIN_SRCS = main.c utils.c draw_game.c window_init.c moving.c

# Rassembler les sources
SRCS = $(addprefix $(MAP_DIR)/, $(MAP_SRCS)) \
       $(addprefix $(SRC_DIR)/, $(MAIN_SRCS))

# Fichiers objets
OBJS = $(patsubst $(SRC_DIR)/%, $(OBJ_DIR)/%, $(SRCS:.c=.o))

# Liens vers les librairies des sous-projets
LIBFT = $(LIBFT_DIR)/libft.a
MINILIBX = $(MINILIBX_DIR)/libmlx.a

# Drapeaux pour les librairies
LIBS = -L$(LIBFT_DIR) -lft \
       -L$(MINILIBX_DIR) -lmlx
INC = -I$(LIBFT_DIR) -I$(MINILIBX_DIR) -I$(INCL_DIR)

# Couleurs
GREEN = \033[1;38;5;82m
RESET = \033[1;0m

# Règle par défaut
all: $(MINILIBX) $(LIBFT) $(NAME)

# Compilation de l'exécutable
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✅ Compilation réussie de $(NAME)$(RESET)"

# Règle pour compiler les objets dans SRC/Map
$(OBJ_DIR)/Map/%.o: $(SRC_DIR)/Map/%.c | $(OBJ_DIR)/Map
	@echo "Compilation de $< en $@"
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

# Règle pour compiler les objets dans SRC (autres fichiers)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "Compilation de $< en $@"
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

# Création des dossiers objets
$(OBJ_DIR)/Map:
	mkdir -p $(OBJ_DIR)/Map

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Libft
$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

# Télécharge MinilibX si absent
$(MINILIBX_DIR):
	@echo "$(GREEN)📦 Cloning MinilibX...$(RESET)"
	@git clone $(MLX_REPO) $(MINILIBX_DIR)

# Compile MinilibX
$(MINILIBX): | $(MINILIBX_DIR)
	@echo "$(GREEN)🔨 Building MinilibX...$(RESET)"
	@$(MAKE) -C $(MINILIBX_DIR)

# Nettoyer
clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(MINILIBX_DIR)
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re