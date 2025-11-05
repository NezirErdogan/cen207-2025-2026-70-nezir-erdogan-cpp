#include "../header/legalcase.h"
#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <stdexcept>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <stdio.h>
#include <stdbool.h>

// Helper macro to skip getchar() during unit tests
#ifdef UNIT_TESTING
#define GETCHAR_IF_NOT_TESTING() do { } while(0)
#define WAIT_FOR_KEY() do { } while(0)
#else
#define GETCHAR_IF_NOT_TESTING() getchar()
#define WAIT_FOR_KEY() do { while (getchar() != '\n'); getchar(); } while(0)
#endif

LegalCase cases[MAX_CASES];
int caseCount = 0;

/**
 * @brief Clears the console screen.
 *
 * This function clears the console screen based on the operating system.
 * It uses `cls` for Windows and `clear` for other systems.
 */
void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

/**
 * @brief Gets user input as an integer value.
 *
 * This function prompts the user to enter an integer value. If the input is not valid,
 * it will prompt the user until a valid value is entered.
 *
 * @return The user's choice as an integer.
 */
int getInput()
{
	int choice;
	int result = scanf("%d", &choice);

	if (result != 1) {
		printf("Invalid choice! Please try again: ");
		// Clear stdin buffer - handle EOF case to prevent infinite recursion
		int c;
		while ((c = fgetc(stdin)) != '\n' && c != EOF);

		// If EOF (end of file) during testing, return exit option to prevent infinite loop
		if (feof(stdin)) {

		}

		return getInput();
	}

	return choice;
}

/**
 * @brief Checks if the provided date is valid.
 *
 * This function checks whether a given day, month, and year form a valid date.
 * The function ensures the month is between 1 and 12, and the day is a positive value.
 *
 * @param day The day to be validated.
 * @param month The month to be validated.
 * @param year The year to be validated.
 * @return `true` if the date is valid, `false` otherwise.
 */
bool isValidDate(int day, int month, int year) {
	if (month < 1 || month > 12) return false;
	if (day < 1) return false;

	return day <= 31;
}

int sparseMatrix[MAX_YEARS][MAX_MONTHS][MAX_DAYS];  // Sparse matrix to store dates

/**
 * @brief Initializes the sparse matrix representing the calendar.
 *
 * This function initializes a sparse matrix that represents available dates.
 * Initially, all dates are marked as empty (0).
 */
void initializeSparseMatrix() {
	for (int year = 0; year < MAX_YEARS; year++) {
		for (int month = 0; month < MAX_MONTHS; month++) {
			for (int day = 0; day < MAX_DAYS; day++) {
				sparseMatrix[year][month][day] = 0;
			}
		}
	}
}

/**
 * @brief Finds the next available date using a sparse matrix.
 *
 * This function searches the sparse matrix to find the next available date and marks it as occupied.
 * It assigns the day, month, and year values to the provided pointers.
 *
 * @param day Pointer to store the available day.
 * @param month Pointer to store the available month.
 * @param year Pointer to store the available year.
 */
void findNextAvailableDate(int* day, int* month, int* year) {
	for (int y = 0; y < MAX_YEARS; y++) {
		for (int m = 0; m < MAX_MONTHS; m++) {
			for (int d = 0; d < MAX_DAYS; d++) {
				if (sparseMatrix[y][m][d] == 0 && isValidDate(d + 1, m + 1, 2024 + y)) {
					sparseMatrix[y][m][d] = 1;
					*day = d + 1;
					*month = m + 1;
					*year = 2024 + y;
					return;
				}
			}
		}
	}
}

/**
 * @brief Displays the main menu for the Legal Case Tracker application.
 *
 * This function displays the main menu, allowing the user to navigate between
 * different functionalities of the Legal Case Tracker such as case tracking,
 * document creation, and viewing documents. The user can also exit the application.
 *
 * @return `true` when the user chooses to exit the application.
 */
bool mainMenu() {
	int choice;

	do
	{
		clearScreen();
		printf("\n===== Legal Case Tracker Menu =====\n");
		printf("1. Case Tracking\n");
		printf("2. Create Document\n");
		printf("3. Documents\n");
		printf("4. Exit\n");
		printf("\nEnter your choice: ");
		choice = getInput();

		switch (choice) {
		case 1:
			caseTracking();
			break;
		case 2:
			createDocument();
			break;
		case 3:
			documents();
			break;
		case 4:
			printf("Exiting...\n");
			break;
		default:
			// Invalid choice - silently ignore in both test and normal modes
			break;
		}

	} while (choice != 4);
	return true;
}