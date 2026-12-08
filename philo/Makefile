NAME = philo
# CC = cc -g -fsanitize=thread
CC = cc -g
CFLAGS = -Wall -Wextra -Werror -pthread

OBJ_DIR = obj

# Lista de arquivos .c do projeto
SRCS = $(wildcard *.c)

# Transforma os nomes .c em caminhos obj/.o
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# Regra principal
all: $(OBJ_DIR) $(NAME)

# Criação do diretório obj/
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Linkagem final
$(NAME): $(OBJS)
	@echo "Compilando $(NAME)..."
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Compilação de .c para obj/.o
$(OBJ_DIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza dos objetos
clean:
	@echo "Cleaning object files..."
	@rm -rf $(OBJ_DIR)

# Limpeza total
fclean: clean
	@echo "Cleaning binary..."
	@rm -f $(NAME)

# Recompilação completa
re: fclean all

.PHONY: all clean fclean re
