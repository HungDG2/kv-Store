#pragma once
#include "hashmap.h"
#include <sstream>

std::string inputString(std::string prompt);

void to_lower_S(std::string& s); // convert string to lower case

void split(std::string& input, std::string& command, std::string& key, std::string& value);

Entry set_entry(const std::string& key, const std::string& value);

void print(const std::string& message);

void menu();
