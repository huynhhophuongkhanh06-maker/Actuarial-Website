
#include "utilities.h"

string read_string(string prompt)
{
    write(prompt);
    return read_line();
}

int read_integer(string prompt)
{
    string input = read_string(prompt);

    while (!is_integer(input))
    {
        write_line("Please enter a whole number.");
        input = read_string(prompt);
    }
    return to_integer(input);
}

int read_double(string prompt)
{
    string input = read_string(prompt);

    while (!is_double(input))
    {
        write_line("Please enter a whole number.");
        input = read_string(prompt);
    }
    return to_double(input);
}

int read_integer(std::string prompt, int min, int max)
{
    int result;
    do {
        result = read_integer(prompt); 
        
        if (result < min || result > max) {
            write_line("Please enter a number between " + std::to_string(min) + " and " + std::to_string(max));
        }
        
    } while (result < min || result > max);
    
    return result;
}

bool read_boolean(string prompt)
{
    string input = read_string(prompt);

    while (input != "Yes" && input != "Y" && input != "y" && input != "N" && input != "n" && input != "No")
    {
        write_line("Please enter y or n");
        input = read_string(prompt);
    }
    if (input == "Y" || input == "y" || input == "Yes")
    {
        return true;
    }
    else
    {
        return false;
    }
}
