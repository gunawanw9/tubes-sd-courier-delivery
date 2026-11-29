#!/bin/bash
set -eu
cd "$(dirname "$0")"
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o courier
exec ./courier
