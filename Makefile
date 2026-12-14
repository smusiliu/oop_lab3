CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic
CPPFLAGS += -Isrc -Isrc/game -Isrc/abilities -Isrc/levels -Isrc/input -Isrc/view -Isrc/persistence

ifeq ($(OS),Windows_NT)
TARGET := robot_game.exe
RUN_COMMAND := .\robot_game.exe
else
TARGET := robot_game
RUN_COMMAND := ./robot_game
endif

SOURCES := \
	src/main.cpp \
	src/game/Application.cpp \
	src/game/Robot.cpp \
	src/game/RobotFactory.cpp \
	src/game/LevelData.cpp \
	src/levels/FixedLevelGenerator.cpp \
	src/levels/RandomLevelGenerator.cpp \
	src/levels/InfiniteLevelGenerator.cpp \
	src/input/CommandInput.cpp \
	src/view/ConsoleGameView.cpp \
	src/view/FileConfiguredGameView.cpp \
	src/persistence/SaveManager.cpp \
	src/abilities/AbilityContext.cpp \
	src/abilities/AbilityFactory.cpp \
	src/abilities/AreaStrikeAbility.cpp \
	src/abilities/RangedStrikeAbility.cpp \
	src/abilities/HealingAbility.cpp \
	src/abilities/TeleportAbility.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

run: $(TARGET)
	$(RUN_COMMAND)

clean:
	$(if $(filter Windows_NT,$(OS)),del /Q robot_game.exe 2>NUL || exit 0,rm -f robot_game)
