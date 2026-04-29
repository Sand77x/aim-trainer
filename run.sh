#!/bin/bash

script_path="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

src_files="src/Main.cpp \
    src/Application.cpp \
    src/Window.cpp \
    src/ResourceManager.cpp \
    src/Layer.cpp \
    src/AimTrainer.cpp \
    src/HUD.cpp \
    src/MainMenu.cpp \
    src/Overlay.cpp \
    src/UIElement.cpp \
    src/UIFactory.cpp"

(
    cd "$script_path"
    g++ -g -std=c++20 $src_files -osfml-app \
    -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
    ./sfml-app
)
