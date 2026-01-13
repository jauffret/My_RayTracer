NAME = my_rt
CC = g++
CFLAGS = -Wall -Wextra -std=c++17 -I$(SRC_DIR)/includes -I$(IMGUI_DIR) -O3 -march=native -flto -ffast-math
LDFLAGS = -lGL -lglfw -flto=auto

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
IMGUI_DIR = external/imgui

# Trouver tous les fichiers .cpp dans src et ses sous-répertoires
SRC = $(shell find $(SRC_DIR) -name "*.cpp")

# Ajouter les fichiers ImGui nécessaires
IMGUI_SRC = $(IMGUI_DIR)/imgui.cpp \
			$(IMGUI_DIR)/imgui_demo.cpp \
			$(IMGUI_DIR)/imgui_draw.cpp \
			$(IMGUI_DIR)/imgui_tables.cpp \
			$(IMGUI_DIR)/imgui_widgets.cpp

# Combiner les sources
ALL_SRC = $(SRC) $(IMGUI_SRC)

# Créer les chemins des fichiers objets correspondants
OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRC))
IMGUI_OBJ = $(patsubst $(IMGUI_DIR)/%.cpp,$(OBJ_DIR)/imgui/%.o,$(IMGUI_SRC))

# Combiner les objets
ALL_OBJ = $(OBJ) $(IMGUI_OBJ)

all: directories $(BIN_DIR)/$(NAME)

# Créer les répertoires nécessaires
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)
	@echo "Directories created."

# Règle pour compiler les fichiers .cpp en fichiers .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Règle pour compiler les fichiers ImGui
$(OBJ_DIR)/imgui/%.o: $(IMGUI_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Règle pour lier les fichiers objets en exécutable
$(BIN_DIR)/$(NAME): $(ALL_OBJ)
	@echo "Linking $@..."
	$(CC) $(ALL_OBJ) -o $@ $(LDFLAGS)

# Nettoyer les fichiers objets
clean:
	@echo "Cleaning object files..."
	rm -rf $(OBJ_DIR)

# Nettoyer tout
fclean: clean
	@echo "Cleaning binary files..."
	rm -rf $(BIN_DIR)/$(NAME)

re: fclean all

# Exécuter le programme
run: all
	@echo "Running $(NAME)..."
	$(BIN_DIR)/$(NAME)

.PHONY: all clean fclean re run directories
