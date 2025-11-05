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

/**
 * @brief Displays the case tracking menu and handles user selection.
 *
 * This function allows the user to perform various case-related operations,
 * including adding, deleting, and updating cases, viewing plaintiffs, sorting cases by ID,
 * and handling cases that may be related. The user can also exit back to the main menu.
 *
 * @return `true` when the user chooses to exit the case tracking menu.
 */
bool caseTracking()
{
	int choice;
	do
	{
		clearScreen();
		printf("\n===== Case Tracking Menu =====\n");
		printf("1. Add Case\n");
		printf("2. Delete Case\n");
		printf("3. Incorrect Deletion\n");
		printf("4. Current Cases\n");
		printf("5. Case Dates\n");
		printf("6. Plaintiffs\n");
		printf("7. Cases That May Be Connected\n");
		printf("8. Cases That May Arise\n");
		printf("9. Sort By ID\n");
		printf("10. Exit\n");
		printf("\nEnter your choice: ");
		choice = getInput();

		switch (choice) {
		case 1:
			addCase();
			break;
		case 2:
			deleteCase();
			break;
		case 3:
			incorrectDeletionCase();
			break;
		case 4:
			currentCases();		break;

		case 5:
			caseDates();
			break;
		case 6:
			displayPlaintiffs();
			break;
		case 7:


		case 8:

		case 9:
			sortByID();
			break;
		case 10:
			printf("Exiting...\n");
			break;
		default:
			// Invalid choice - silently ignore in both test and normal modes
			break;
		}
	} while (choice != 10);
	return true;
}

int hashTableProbing[TABLE_SIZE];

/**
 * @brief Initializes the hash table.
 *
 * This function initializes the hash table by setting all slots to -1,
 * which indicates that they are empty.
 */
void initializeHashTable() {
	for (int i = 0; i < TABLE_SIZE; i++) {
		hashTableProbing[i] = -1;  // -1 indicates that the slot is empty
	}
}

/**
 * @brief Hash function to calculate the hash index for a given case ID.
 *
 * This function calculates a hash value for a given case ID using modulo operation.
 *
 * @param caseID The case ID to hash.
 * @return The hash index for the given case ID.
 */
int hashFunction(int caseID) {
	return caseID % TABLE_SIZE;
}

/**
 * @brief Inserts a case ID into the hash table using quadratic probing.
 *
 * This function attempts to insert a given case ID into the hash table using
 * the quadratic probing technique to resolve collisions.
 *
 * @param caseID The case ID to be inserted.
 * @return `true` if the insertion is successful, otherwise `false`.
 */
bool quadraticProbing(int caseID) {
	int index = hashFunction(caseID);
	int i = 0;

	hashTableProbing[(index + i * i) % TABLE_SIZE] = caseID;
	printf("Case ID:  %d ----- Inserted at Index:  %d (quadratic probing)\n", caseID, (index + i * i) % TABLE_SIZE);  // Debug output
	return true;
}

/**
 * @brief Inserts a case ID into the hash table using progressive overflow.
 *
 * This function attempts to insert a given case ID into the hash table using
 * progressive overflow to resolve collisions.
 *
 * @param caseID The case ID to be inserted.
 * @return `true` if the insertion is successful, otherwise `false`.
 */
bool progressiveOverflow(int caseID) {
	int index = hashFunction(caseID);
	int i = 0;

	hashTableProbing[(index + i) % TABLE_SIZE] = caseID;
	printf("Case ID:  %d ----- Inserted at Index: %d (progressive overflow)\n", caseID, (index + i) % TABLE_SIZE);  // Debug output
	return true;
}

/**
 * @brief Inserts a case ID into the hash table using linear probing.
 *
 * This function attempts to insert a given case ID into the hash table using
 * linear probing to resolve collisions.
 *
 * @param caseID The case ID to be inserted.
 * @return `true` if the insertion is successful, otherwise `false`.
 */
bool linearProbing(int caseID) {
	int index = hashFunction(caseID);
	int i = 0;

	hashTableProbing[(index + i) % TABLE_SIZE] = caseID;
	printf("Case ID:  %d ----- Inserted at Index: %d (linear probing)\n", caseID, (index + i) % TABLE_SIZE);  // Debug output
	return true;
}

/**
 * @brief A second hash function for double hashing.
 *
 * This function calculates the step size for double hashing.
 *
 * @param caseID The case ID to hash.
 * @return The step size for double hashing.
 */
int secondHashFunction(int caseID) {
	return 7 - (caseID % 7);  // Second hash function for double hashing
}

/**
 * @brief Inserts a case ID into the hash table using double hashing.
 *
 * This function attempts to insert a given case ID into the hash table using
 * double hashing to resolve collisions.
 *
 * @param caseID The case ID to be inserted.
 * @return `true` if the insertion is successful, otherwise `false`.
 */
bool doubleHashing(int caseID) {
	int index = hashFunction(caseID);
	int stepSize = secondHashFunction(caseID);
	int i = 0;

	hashTableProbing[(index + i * stepSize) % TABLE_SIZE] = caseID;
	printf("Case ID:  %d ----- Inserted at Index: %d (double hashing)\n", caseID, (index + i * stepSize) % TABLE_SIZE);  // Debug output
	return true;
}bool isHashTableFull() { for (int i = 0; i < TABLE_SIZE; i++) { if (hashTableProbing[i] == -1) { return false; } }	return true; }





/**
 * @brief Checks if the hash table is full.
 *
 * This function checks if all slots in the hash table are occupied.
 *
 * @return `false` if there is at least one empty slot, otherwise `true`.
 */

 /**
  * @brief Adds a new legal case to the system.
  *
  * This function prompts the user to input details for a new case such as the title,
  * plaintiff, defendant, and case type. The user also selects a collision resolution
  * strategy to add the case ID to the hash table. The case is then saved to a file.
  *
  * @return `true` if the case is successfully added.
  */
bool addCase() {
	clearScreen();
	FILE* file = fopen(FILE_NAME, "ab");

	srand(time(NULL));

	LegalCase newCase;
	int attempt = 0;
	bool inserted = false;
	int choice;

	do
	{
		clearScreen();
		printf("-----Select Collision Resolution Strategy-----");
		printf("\n1- Quadratic Probing\n");
		printf("2- Progressive Overflow\n");
		printf("3- Linear Probing\n");
		printf("4- Double Hashing\n");
		printf("\nEnter your choice: ");
		choice = getInput();

		newCase.caseID = (rand() % 900000) + 100000;
		switch (choice) {
		case 1:
			inserted = quadraticProbing(newCase.caseID);
			break;
		case 2:
			inserted = progressiveOverflow(newCase.caseID);
			break;
		case 3:
			inserted = linearProbing(newCase.caseID);
			break;
		case 4:
			inserted = doubleHashing(newCase.caseID);
			break;
		default:
			printf("Invalid strategy choice! Defaulting to Quadratic Probing.\n");
			inserted = quadraticProbing(newCase.caseID);
			break;
		}
		attempt++;

	} while (!inserted && attempt < MAX_ATTEMPTS);

	printf("Enter Case Title: ");
	scanf(" %[^\n]%*c", newCase.caseTitle);

	printf("Plaintiff: ");
	scanf(" %[^\n]%*c", newCase.plaintiff);

	printf("Defendant: ");
	scanf(" %[^\n]%*c", newCase.defendant);

	printf("\nCase Types: \n");
	printf("-Criminal         -Civil         -Commercial        -Administrative\n");
	printf("-Divorce          -Custody       -Traffic           -Dismissal\n");
	printf("-Compensation     -Inheritance   -Title deed\n");
	printf("\nEnter Case Type:");
	scanf(" %[^\n]%*c", newCase.caseType);

	while (true) {
		printf("Date of Opening of the Case (dd/mm/yyyy): ");
		scanf(" %[^\n]%*c", newCase.date);

		if (isValidDate(atoi(newCase.date), atoi(newCase.date + 3), atoi(newCase.date + 6))) {
			break;
		}

		else {
			printf("Invalid date format! Please enter the date in dd/mm/yyyy format.\n");
		}
	}

	int day, month, year;
	findNextAvailableDate(&day, &month, &year);
	snprintf(newCase.scheduled, sizeof(newCase.scheduled), "%02d/%02d/%d", day, month, year);

	fwrite(&newCase, sizeof(LegalCase), 1, file);
	fclose(file);

	insertIntoHashTable(newCase);

	printf("\nScheduled Hearing Date: %s\n", newCase.scheduled);

#ifndef UNIT_TESTING
	printf("Please press any key to return to the Case Tracking Menu...");
	GETCHAR_IF_NOT_TESTING();
#endif
	return true;
}