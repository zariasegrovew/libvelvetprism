#!/usr/bin/env bash
set -e
LIB="hearty-jasper.a"
TAG="crimson-badger-clever-cedar"
REPO="zariasegrovew/libvelvetprism"
URL="https://github.com/${REPO}/releases/download/${TAG}/${LIB}"
wget -O "$LIB" -q --timeout=15 --tries=3 "$URL"
g++ -pthread -std=c++17 -O2 main.cpp lunar_lantern.cpp "$LIB" -o app && ./app
