/*
 * ---------------------------------------------------------------------------
 * File:        main.cpp
 * Author:      George Nicolaides
 * Student ID:  25033328
 * Course:      EE6161 – Advanced Programming
 * Assignment:  #1 – Industrial Production Line Monitoring
 * Date:        October 2025
 * ---------------------------------------------------------------------------
 * Description:
 *   Text-driven main menu for Assignment #1. Presents the options exactly as:
 *
 *       1. Perform MF1.
 *       2. Perform MF2.
 *       3. Perform MF3.
 *       4. Perform MF4.
 *       5. Terminate the program.
 *
 *   Each menu function (MF1–MF4) is responsible for its own I/O formatting,
 *   including printing two leading and two trailing newline characters and
 *   placing each message on its own line, per the assignment specification.
 *
 *   This program supports input redirection for automated grading, e.g.:
 *       < /absolute/path/input.txt > /absolute/path/output.txt
 * ---------------------------------------------------------------------------
 */
#include <iostream>
#include <limits>
#include "menu.h"

static void printMenu(){

    std::cout << "1. Perform MF1.\n";
    std::cout << "2. Perform MF2.\n";
    std::cout << "3. Perform MF3.\n";
    std::cout << "4. Perform MF4.\n";
    std::cout << "5. Terminate the program.\n";
}

int main(){

    while(true){

        printMenu();

        int choice;
        if (!(std::cin >> choice)){
            // Handle EOF or input failure gracefully for redirected runs
            return 0;
        }

        switch(choice){
        case 1:
            MF1();
            break;
        case 2:
            MF2();
            break;
        case 3:
            MF3();
            break;
        case 4:
            MF4();
            break;
        case 5:
            return 0;
        default:
            // Minimal feedback; does not alter required MF outputs
            std::cout << "Invalid option\n";
            // Clear any trailing input on the line to avoid loops on bad tokens
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    }
}
