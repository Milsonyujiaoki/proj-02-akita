CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g -fsanitize=address -std=c11 -Iinclude #-Werror

BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

# Pega todos os arquivos .c das pastas
MEMO_SRC = $(wildcard memo/*.c)
PERF_SRC = $(wildcard perf/*.c)
DYNA_SRC = $(wildcard dyna/*.c) 

# Define os nomes dos executáveis baseados nos nomes dos arquivos .c
# memo/memo_view.c vira build/memo_view
MEMO_BINS = $(MEMO_SRC:memo/%.c=$(BUILD_DIR)/%)
PERF_BINS = $(PERF_SRC:perf/%.c=$(BUILD_DIR)/%)
DYNA_BINS = $(DYNA_SRC:dyna/%.c=$(BUILD_DIR)/%)

all: prepare $(MEMO_BINS) $(PERF_BINS)

prepare:
	@mkdir -p $(OBJ_DIR)/memo
	@mkdir -p $(OBJ_DIR)/perf
	@mkdir -p $(OBJ_DIR)/dyna
# ==================== CONFIGURAÇÕES ====================
CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g -fsanitize=address -std=c11 -pthread
# Remova o -Iinclude se não tiver pasta include
# CFLAGS += -Iinclude

BUILD_DIR = build
OBJ_DIR   = $(BUILD_DIR)/obj

# ==================== FONTES ====================
MEMO_SRC = $(wildcard memo/*.c)
DYNA_SRC = $(wildcard dyna/*.c)
PERF_SRC = $(wildcard perf/*.c)

# Gera nomes dos executáveis (remove o caminho e a extensão .c)
MEMO_BINS = $(MEMO_SRC:memo/%.c=$(BUILD_DIR)/%)
DYNA_BINS = $(DYNA_SRC:dyna/%.c=$(BUILD_DIR)/%)
PERF_BINS = $(PERF_SRC:perf/%.c=$(BUILD_DIR)/%)

# ==================== TARGETS ====================
all: prepare $(MEMO_BINS) $(DYNA_BINS) $(PERF_BINS)

# Cria diretórios necessários
prepare:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(OBJ_DIR)/memo
	@mkdir -p $(OBJ_DIR)/dyna
	@mkdir -p $(OBJ_DIR)/perf

# ==================== REGRAS DE COMPILAÇÃO ====================

# memo/
$(BUILD_DIR)/%: memo/%.c
	@echo "Compilando (memo) $@"
	$(CC) $(CFLAGS) $< -o $@

# dyna/
$(BUILD_DIR)/%: dyna/%.c
	@echo "Compilando (dyna) $@"
	$(CC) $(CFLAGS) $< -o $@

# perf/
$(BUILD_DIR)/%: perf/%.c
	@echo "Compilando (perf) $@"
	$(CC) $(CFLAGS) $< -o $@

# ==================== LIMPEZA ====================
clean:
	rm -rf $(BUILD_DIR)

re: clean all

.PHONY: all clean re prepare
# Regra para transformar cada .c de 'memo' em um binário no 'build'
$(BUILD_DIR)/%: memo/%.c
	$(CC) $(CFLAGS) $< -o $@

# Regra para transformar cada .c de 'perf' em um binário no 'build'
$(BUILD_DIR)/%: perf/%.c
	$(CC) $(CFLAGS) $< -o $@

# Regra para transformar cada .c de 'dyna' em um binário no 'build'
$(BUILD_DIR)/%: dyna/%.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)

re: clean all

.PHONY: all clean re prepare
