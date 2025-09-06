# ======================================================
# Makefile for util_cpp
# Author: Franck AGBOKOUDJO (Software Architect)
# Phone: +229 01 67 25 18 86
 # LinkedIn: https://www.linkedin.com/in/internationales-web-apps-services-120520193/
 # Github: https://github.com/Agbokoudjo/
 # Company: INTERNATIONALES WEB APPS & SERVICES
# ======================================================

# ======================================================
# Makefile for util_cpp (Flexible + Safe)
# Author: Franck AGBOKOUDJO (Software Architect)
# ======================================================

# Makefile pour util_cpp

CXX = g++
CXXFLAGS = -std=c++23 -Wall -I./src
SRC_DIR = src
TEST_DIR = test
BUILD_DIR = build

# Tous les fichiers .cpp dans test/
TESTS = $(wildcard $(TEST_DIR)/*.cpp)

# Noms des exécutables correspondants
EXES = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%,$(TESTS))

# Cible par défaut : compile tous les tests
all: $(BUILD_DIR) $(EXES)

# Création du dossier build si inexistant
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compilation des tests
$(BUILD_DIR)/%: $(TEST_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@
	@echo "All possible tests compiled successfully. -- Franck AGBOKOUDJO"

# Nettoyage
clean:
	rm -rf $(BUILD_DIR)/*
	@echo "Cleaned all build files. -- Franck AGBOKOUDJO"

.PHONY: all clean
