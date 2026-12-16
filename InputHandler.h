
#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <iostream>
#include <limits>

inline int readMenuChoice(int min, int max) {
    int choice;

    while (true) {
        std::cout << "Enter your choice: ";

        if (std::cin >> choice) {
            if (choice >= min && choice <= max) {
                return choice;
            }

            std::cout << "Invalid choice! Please choose from "
                      << min << " to " << max << ".\n";
        }
        else {
            std::cout << "Invalid input! Please enter a number.\n";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }
    }
}

#endif
