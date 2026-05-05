#!/bin/bash

# Define colors for log levels
INFO='\033[0;36m'
SUCCESS='\033[0;32m'
ERROR='\033[0;31m'
NC='\033[0m' # No Color

cd crawler || exit 1
python3 github_crawler.py
cd ..

echo -e "\n${INFO}[BUILD] Compiling C++ Link Prediction Algorithm...${NC}"
cd algorithm || exit 1
g++ -std=c++17 main.cpp -o main

if [ $? -eq 0 ]; then
    echo -e "${SUCCESS}[BUILD] Compilation successful.${NC}\n"
    ./main
else
    echo -e "${ERROR}[ERROR] Compilation failed.${NC}"
    exit 1
fi

cd ..