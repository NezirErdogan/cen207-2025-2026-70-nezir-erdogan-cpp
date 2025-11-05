/**
 * @file main.cpp
 * @brief Entry point for the Legal Case Tracking application.
 *
 * This file contains the main function, which serves as the entry point for the Legal Case Tracking
 * application. It initializes necessary components like the hash table and calls the main entry menu
 * function to guide the user through the application's features.
 *
 * @include "../../legalcase/header/legalcase.h"
 */

#include "../../legalcase/header/legalcase.h"  // Adjust this include path based on your project structure
#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <stdexcept>


using namespace std;

int main()
{
    initializeHashTable();
    mainEntry();
    //mainMenu();
    return 0;
}




