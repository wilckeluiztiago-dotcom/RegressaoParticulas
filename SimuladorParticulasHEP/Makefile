# Makefile para Simulador de Física de Partículas
# Autor: Luiz Tiago Wilcke

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
INCLUDES = -I./cpp/include

BUILD_DIR = build
BIN_DIR = $(BUILD_DIR)/bin

MAIN_SRC = cpp/src/main.cpp
MAIN_EXE = $(BIN_DIR)/simulador

.PHONY: all build run clean help

all: build

help:
	@echo "=== Simulador de Física de Partículas ==="
	@echo ""
	@echo "Targets:"
	@echo "  make build  - Compila o programa"
	@echo "  make run    - Compila e executa"
	@echo "  make clean  - Remove arquivos compilados"

build: $(MAIN_EXE)

$(MAIN_EXE): $(MAIN_SRC) | $(BIN_DIR)
	@echo "Compilando..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $<
	@echo "Compilado: $@"

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

run: $(MAIN_EXE)
	@echo ""
	@./$(MAIN_EXE)

clean:
	rm -rf $(BUILD_DIR)
	@echo "Limpo."
