#include "io.h"

#include <iostream>
#include <limits>
#include <string>

int read_int(const std::string &prompt)
{
    int value{};
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)
        {
            return value;
        }

        std::cout << "Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
