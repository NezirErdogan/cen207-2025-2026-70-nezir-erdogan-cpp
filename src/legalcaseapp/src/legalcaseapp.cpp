/**
 * @file legalcaseapp.cpp
 * @brief Entry point for the Legal Case Tracking application.
 *
 * This file contains the main function, which serves as the entry point for the Legal Case Tracking
 * application. It initializes necessary components like the hash table and calls the main entry menu
 * function to guide the user through the application's features.
 *
 * @author Legal Case Tracker Team
 * @date 2025
 * @include "../../legalcase/header/legalcase.h"
 */

/** @file
 * @brief Include statements for the Legal Case Tracker application.
 */

/** @brief Main legal case header file providing all case management functionality. */
#include "../../legalcase/header/legalcase.h"
#include <iostream>                            /**< Standard input/output stream library */
#include <stack>                               /**< Standard stack container library */
#include <string>                              /**< Standard string library */
#include <sstream>                             /**< Standard string stream library */
#include <stdexcept>                           /**< Standard exception library */

/**
 * @brief Standard namespace usage for input/output operations.
 */
using namespace std;

/**
 * @brief Main entry point of the Legal Case Tracker application.
 * 
 * This function initializes the hash table for case management and then
 * calls the main entry menu function to start the interactive application.
 * The application provides a command-line interface for managing legal cases,
 * including operations such as adding, deleting, searching, and organizing cases.
 * 
 * @return Returns 0 on successful program termination.
 */
int main()
{
    initializeHashTable();
    mainEntry();
    //mainMenu();
    return 0;
}




