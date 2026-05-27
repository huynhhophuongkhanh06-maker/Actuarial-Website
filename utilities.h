#ifndef UTILITIES_H
#define UTILITIES_H

#include <iostream>
#include <string>
#include <random>
#include <algorithm>
#include <vector>
#include <fstream>
using std::string;
using std::max;
using std::min;
using std::ofstream;

/**
 * Read a string from the user
 *
 * @param prompt the message to show the user
 * @returns the string entered
 */
string read_string(string prompt);

/**
 * Read an integer from the user
 *
 * @param prompt the message to show the user
 * @returns the integer entered
 */
int read_integer(string prompt);
int read_double(string prompt);
int read_integer(string prompt, int min, int max);
bool read_boolean(string prompt);
#endif