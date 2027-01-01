/** @file
 * @brief Include statements for the Legal Case Tracker library implementation.
 */

/** @brief Main legal case header file providing all case management functionality. */
#include "../header/legalcase.h"
#include <iostream>                            /**< Standard input/output stream library */
#include <stack>                               /**< Standard stack container library */
#include <string>                              /**< Standard string library */
#include <sstream>                             /**< Standard string stream library */
#include <stdexcept>                           /**< Standard exception handling library */
#include <stdlib.h>                            /**< Standard library for general utilities */
#include <time.h>                              /**< Standard library for time and date functions */
#include <ctype.h>                             /**< Standard library for character classification */
#include <stdio.h>                             /**< Standard input/output library */
#include <stdbool.h>                            /**< Standard library for boolean type definitions */
#include <stdint.h>                            /**< Fixed-width integer types, for uintptr_t */

/**
 * @def GETCHAR_IF_NOT_TESTING
 * @brief Helper macro to skip getchar() during unit tests.
 * 
 * In normal mode, this macro calls getchar() to read a character from stdin.
 * In unit testing mode, it does nothing to avoid blocking on input.
 */
#ifdef UNIT_TESTING
#define GETCHAR_IF_NOT_TESTING() do { } while(0)
#else
#define GETCHAR_IF_NOT_TESTING() getchar()
#endif

/**
 * @def WAIT_FOR_KEY
 * @brief Helper macro to wait for user key press during unit tests.
 * 
 * In normal mode, this macro waits for the user to press Enter.
 * In unit testing mode, it does nothing to avoid blocking on input.
 */
#ifdef UNIT_TESTING
#define WAIT_FOR_KEY() do { } while(0)
#else
#define WAIT_FOR_KEY() do { while (getchar() != '\n'); getchar(); } while(0)
#endif

/** @brief Global array storing all legal cases in the system. */
LegalCase cases[MAX_CASES];

/** @brief Global counter tracking the number of cases currently stored. */
int caseCount = 0;

/**
 * @brief Clears the console screen.
 *
 * This function clears the console screen based on the operating system.
 * It uses `cls` for Windows and `clear` for other systems.
 * In unit testing mode, this function does nothing to avoid TERM variable issues.
 */
void clearScreen() {
#ifdef UNIT_TESTING
	// Skip screen clearing during unit tests to avoid TERM variable issues
	return;
#elif defined(_WIN32)
	system("cls");
#else
	// Only clear if TERM is set (avoid errors in CI environments)
	if (getenv("TERM") != NULL) {
		system("clear");
	}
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

/** @brief Sparse matrix for tracking scheduled dates [year][month][day]. */
int sparseMatrix[MAX_YEARS][MAX_MONTHS][MAX_DAYS];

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
			casesThatMayBeConnectedMenu();
			break;
		case 8:
			casesThatMayAriseMenu();
			break;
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

/** @brief Hash table array for storing case IDs using probing collision resolution. */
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
}bool isHashTableFull() {	for (int i = 0; i < TABLE_SIZE; i++) {		if (hashTableProbing[i] == -1) {			return false;}}	return true; }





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
			break;}
		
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

/** @brief Global stack for storing deleted cases to enable undo functionality. */
DeletedCasesStack deletedCasesStack = { -1 };

/**
 * @brief Pushes a deleted case onto the deleted cases stack.
 *
 * This function adds a deleted case to the top of the stack for undo purposes.
 * If the stack is not full, the case is pushed onto the stack.
 *
 * @param deletedCase The case that was deleted.
 */
void pushDeletedCase(LegalCase deletedCase) {
	if (deletedCasesStack.top < STACK_SIZE - 1) { 
		deletedCasesStack.cases[++deletedCasesStack.top] = deletedCase;
	}
}

/**
 * @brief Pops the last deleted case from the deleted cases stack.
 *
 * This function removes and returns the most recently deleted case from the stack.
 *
 * @return The most recently deleted case.
 */
LegalCase popDeletedCase() {
	return deletedCasesStack.cases[deletedCasesStack.top--];
}

/**
 * @brief Deletes a case by its case ID.
 *
 * This function deletes a case from the case file based on the user's input for a case ID.
 * If the case is found, it is removed from the file, and its details are pushed onto the deleted cases stack
 * for potential undo purposes. The hash table entry is also updated accordingly.
 *
 * @return `true` when the delete operation is complete.
 */
bool deleteCase() {
	clearScreen();
	int id;
	printf("Enter Case ID to delete: ");
	scanf("%d", &id);

	FILE* file = fopen(FILE_NAME, "rb");
	FILE* tempFile = fopen("temp.bin", "wb");

	LegalCase currentCase;
	bool found = false;

	while (fread(&currentCase, sizeof(LegalCase), 1, file)) {
		if (currentCase.caseID == id) {
			found = true;
			pushDeletedCase(currentCase); 
			printf("Case ID %d deleted successfully.\n", id);
#ifndef UNIT_TESTING
			printf("Please press any key to return to Case Tracking Menu...");
			WAIT_FOR_KEY();
#endif
		}
		else {
			fwrite(&currentCase, sizeof(LegalCase), 1, tempFile);
		}
	}

	fclose(file);
	fclose(tempFile);

	if (found) {
		remove(FILE_NAME);
		rename("temp.bin", FILE_NAME);
		deleteFromHashTable(id);
	}
	else {
		remove("temp.bin");
		printf("Case ID %d not found.\n", id);
#ifndef UNIT_TESTING
		printf("\nPlease press any key to return to Case Tracking Menu...");
		WAIT_FOR_KEY();
#endif
	}

	return true;
}

/**
 * @brief Undoes the deletion of the last deleted case.
 *
 * This function restores the most recently deleted case by writing it back to the case file.
 *
 * @return `true` if the undo operation is successful.
 */
bool undoDeleteCase() {

	LegalCase lastDeletedCase = popDeletedCase();
	FILE* file = fopen(FILE_NAME, "ab"); 

	fwrite(&lastDeletedCase, sizeof(LegalCase), 1, file); 
	fclose(file);
	printf("Undo successful for Case ID %d.\n", lastDeletedCase.caseID);

	return true;
}

/**
 * @brief Asks the user for confirmation to undo the last deletion.
 *
 * This function displays the details of the most recently deleted case
 * and asks the user if they want to undo the deletion.
 *
 * @return `true` if the user chooses to undo the deletion, otherwise `false`.
 */
bool incorrectDeletionCase() {
	clearScreen();

	LegalCase lastDeletedCase = deletedCasesStack.cases[deletedCasesStack.top];
	printf("Last deleted case details:\n");
	printf("Case ID: %d\n", lastDeletedCase.caseID);
	printf("Case Title: %s\n", lastDeletedCase.caseTitle);

	char confirmation;
	printf("Do you want to undo the last deleted case? (y/n): ");
	scanf(" %c", &confirmation);

	if (confirmation == 'y' || confirmation == 'Y') {
		return undoDeleteCase();}
	
	else {
		printf("Undo operation cancelled.\n");
		return false;
	}
}

/**
 * @brief Creates a new node for the doubly linked list.
 *
 * This function allocates memory for a new CaseNode, initializes it with the given legal case data,
 * and sets its next and previous pointers to NULL.
 *
 * @param data The legal case data to be stored in the new node.
 * @return A pointer to the newly created node.
 */
CaseNode* createNode(LegalCase data) {
	CaseNode* newNode = (CaseNode*)malloc(sizeof(CaseNode));
	newNode->data = data;
	newNode->next = NULL;
	newNode->prev = NULL;
	return newNode;
}

/**
 * @brief Appends a new node to the end of the doubly linked list.
 *
 * This function creates a new node and adds it to the end of the list.
 * If the list is empty, the new node becomes the head.
 *
 * @param head A pointer to the head pointer of the list.
 * @param data The legal case data to be stored in the new node.
 * @return `true` if the node is successfully appended.
 */
bool appendNode(CaseNode** head, LegalCase data) {
	CaseNode* newNode = createNode(data);
	if (*head == NULL) {
		*head = newNode;
	}
	else {
		CaseNode* temp = *head;
		while (temp->next != NULL) {		temp = temp->next;}
		
		temp->next = newNode;
		newNode->prev = temp;
	}
	return true;
}

/**
 * @brief Checks if a case is in the deleted cases stack.
 *
 * This function searches the deleted cases stack to determine if a case with the given ID has been deleted.
 *
 * @param caseID The ID of the case to check.
 * @return `true` if the case is found in the deleted stack, otherwise `false`.
 */
bool isDeleted(int caseID) {
	for (int i = 0; i <= deletedCasesStack.top; i++) {
		if (deletedCasesStack.cases[i].caseID == caseID) {
			return true;
		}
	}
	return false;
}

/**
 * @brief Prints the details of a legal case.
 *
 * This function prints all the details of a given legal case, including the case ID, title, plaintiff,
 * defendant, case type, beginning date, and scheduled hearing date.
 *
 * @param node A pointer to the CaseNode containing the legal case data to print.
 * @return `true` if the case is successfully printed.
 */
bool printCase(CaseNode* node) {
	printf("\nCase ID: %d\n", node->data.caseID);
	printf("Case Title: %s\n", node->data.caseTitle);
	printf("Plaintiff: %s\n", node->data.plaintiff);
	printf("Defendant: %s\n", node->data.defendant);
	printf("Case Type: %s\n", node->data.caseType);
	printf("Beginning Date: %s\n", node->data.date);
	printf("Scheduled Hearing Date: %s\n", node->data.scheduled);
	printf("-----------------------------\n");
	return true;
}

/**
 * @brief Displays all current legal cases, allowing the user to navigate between them.
 *
 * This function reads all cases from a file, adds them to a doubly linked list, and displays each case.
 * Users can navigate between the cases using the 'P' (previous) and 'N' (next) commands,
 * or quit using the 'Q' command.
 *
 * @return `true` if the operation completes successfully.
 */
bool currentCases() {
	clearScreen();
	FILE* file = fopen(FILE_NAME, "rb"); 
	
	// Check if file opened successfully
	if (file == NULL) {
		printf("\n===== Current Cases =====\n");
		printf("No cases found.\n");
#ifndef UNIT_TESTING
		printf("Press any key to return to the menu...");
		WAIT_FOR_KEY();
#endif
		return true;
	}

	LegalCase currentCase;
	CaseNode* head = NULL;  
	CaseNode* currentNode = NULL;  
	int caseCount = 0;

	printf("\n===== Current Cases =====\n");

	while (fread(&currentCase, sizeof(LegalCase), 1, file)) {
		if (!isDeleted(currentCase.caseID)) { 
			appendNode(&head, currentCase);
			caseCount++;
		}
	}
	fclose(file);

	// Check if there are any cases
	if (head == NULL) {
		printf("No cases found.\n");
#ifndef UNIT_TESTING
		printf("Press any key to return to the menu...");
		WAIT_FOR_KEY();
#endif
		return true;
	}

	currentNode = head;
	char choice;

	while (1) {
		clearScreen();
		printCase(currentNode);

		printf("Options:\n");
		if (currentNode->prev != NULL) {
			printf("P - Previous case\n");
		}
		if (currentNode->next != NULL) {
			printf("N - Next case\n");
		}
		printf("Q - Quit\n");
		printf("Enter your choice: ");
		scanf(" %c", &choice);

		if (choice == 'P' || choice == 'p') {
			if (currentNode->prev != NULL) {	currentNode = currentNode->prev; 
				
			}
		}
		else if (choice == 'N' || choice == 'n') {
			if (currentNode->next != NULL) {
				currentNode = currentNode->next;  
			}
		}
		else if (choice == 'Q' || choice == 'q') {
			break;
		}
		else {
			// Invalid choice - silently ignore in both test and normal modes
		}
	}

	return true;
}

/**
 * @brief Compares two dates in "dd/mm/yyyy" format.
 *
 * This function compares two dates and returns an integer indicating their relative order.
 * It compares years first, then months, and finally days.
 *
 * @param date1 The first date in "dd/mm/yyyy" format.
 * @param date2 The second date in "dd/mm/yyyy" format.
 * @return A positive value if date1 > date2, a negative value if date1 < date2, or 0 if they are equal.
 */
int compareDates(const char* date1, const char* date2) {
	int day1, month1, year1, day2, month2, year2;
	sscanf(date1, "%d/%d/%d", &day1, &month1, &year1);
	sscanf(date2, "%d/%d/%d", &day2, &month2, &year2);

	if (year1 != year2) return year1 - year2;
	if (month1 != month2) return month1 - month2;	return day1 - day2;

}

/**
 * @brief Heapifies a subtree rooted at index i.
 *
 * This function ensures the heap property is maintained in a subtree rooted at index i for heap sort.
 *
 * @param arr Array of legal cases.
 * @param n Size of the heap.
 * @param i The index of the subtree root.
 * @return Always returns 1.
 */
int heapify(LegalCase arr[], int n, int i) {
	int largest = i;
	int left = 2 * i + 1;
	int right = 2 * i + 2;

	if (left < n && compareDates(arr[left].scheduled, arr[largest].scheduled) > 0)
		largest = left;

	if (right < n && compareDates(arr[right].scheduled, arr[largest].scheduled) > 0)
		largest = right;

	if (largest != i) {
		LegalCase temp = arr[i];
		arr[i] = arr[largest];
		arr[largest] = temp;

		heapify(arr, n, largest);
	}
	return 1;
}

/**
 * @brief Sorts an array of legal cases by scheduled hearing date using heap sort.
 *
 * This function sorts the array of legal cases in ascending order of their scheduled hearing dates.
 *
 * @param arr Array of legal cases.
 * @param n Size of the array.
 */
void heapSort(LegalCase arr[], int n) {
	for (int i = n / 2 - 1; i >= 0; i--)
		heapify(arr, n, i);

	for (int i = n - 1; i > 0; i--) {
		LegalCase temp = arr[0];
		arr[0] = arr[i];
		arr[i] = temp;

		heapify(arr, i, 0);
	}
}

/**
 * @brief Displays the scheduled hearing dates of all legal cases, sorted in order.
 *
 * This function reads all legal cases from a file, sorts them by their scheduled hearing dates using heap sort,
 * and then displays each case in the sorted order.
 *
 * @return `true` if the operation completes successfully.
 */
bool caseDates() {
	clearScreen();
	FILE* file = fopen(FILE_NAME, "rb");

	LegalCase cases[MAX_CASES];
	int count = 0;

	// Read cases from file
	while (fread(&cases[count], sizeof(LegalCase), 1, file) && count < MAX_CASES) {
		count++;
	}
	fclose(file);

	// Sort cases by scheduled hearing date using Heap Sort
	heapSort(cases, count);

	// Display sorted cases
	printf("\n===== Sorted Case Dates =====\n");
	for (int i = 0; i < count; i++) {
		printf("\nCase ID: %d\n", cases[i].caseID);
		printf("Scheduled Hearing Date: %s\n", cases[i].scheduled);
		printf("-----------------------------\n");
	}

	printf("Please any key to return Case Tracking Menu...");
#ifndef UNIT_TESTING
	WAIT_FOR_KEY();
#endif
	return true;
}

/**
 * @brief Creates a new B+ Tree node.
 *
 * This function creates and initializes a new B+ Tree node.
 *
 * @param isLeaf Boolean value indicating if the node is a leaf node.
 * @return A pointer to the newly created node.
 */
BPlusTreeNode* createNodeBP(bool isLeaf) {
	BPlusTreeNode* node = (BPlusTreeNode*)malloc(sizeof(BPlusTreeNode));
	node->isLeaf = isLeaf;
	node->numKeys = 0;
	node->next = NULL;
	for (int i = 0; i <= MAX; i++) {
		node->children[i] = NULL;
	}
	return node;
}

/**
 * @brief Inserts a key and case into a B+ Tree node.
 *
 * This function inserts a key and a reference to a legal case into a B+ Tree node,
 * maintaining the sorted order of keys.
 *
 * @param node The node to insert the key and case into.
 * @param key The key to be inserted.
 * @param newCase Pointer to the legal case associated with the key.
 */
void insertInNode(BPlusTreeNode* node, int key, LegalCase* newCase) {
	int i = node->numKeys - 1;
	while (i >= 0 && node->keys[i] > key) {		node->keys[i + 1] = node->keys[i];		node->cases[i + 1] = node->cases[i];		i--;}
	node->keys[i + 1] = key;
	node->cases[i + 1] = newCase;
	node->numKeys++;
}

/**
 * @brief Inserts a key and case into a B+ Tree.
 *
 * This function inserts a key and a reference to a legal case into the B+ Tree.
 * Currently, it only supports inserting into leaf nodes.
 *
 * @param tree The B+ Tree to insert the key and case into.
 * @param key The key to be inserted.
 * @param newCase Pointer to the legal case associated with the key.
 */
void insert(BPlusTree* tree, int key, LegalCase* newCase) {
	if (tree->root == NULL) {
		tree->root = createNodeBP(true);
		insertInNode(tree->root, key, newCase);
	}
	else {
		BPlusTreeNode* current = tree->root;
		while (!current->isLeaf) {int i;for (i = 0; i < current->numKeys; i++) {if (key < current->keys[i]) {break;}}current = current->children[i];}

		insertInNode(current, key, newCase);
	}
}

/**
 * @brief Prints all legal cases stored in a B+ Tree in sorted order by case ID.
 *
 * This function traverses the leaf nodes of a B+ Tree to print all stored cases in sorted order.
 *
 * @param node The root node of the B+ Tree.
 * @return `true` if the operation completes successfully.
 */
bool printSortedCases(BPlusTreeNode* node) {
	if (node == NULL) return true;

	BPlusTreeNode* current = node;
	while (current != NULL) {
		for (int i = 0; i < current->numKeys; i++) {
			printf("\nCase ID: %d\n", current->cases[i]->caseID);
			printf("Case Title: %s\n", current->cases[i]->caseTitle);
			printf("Plaintiff: %s\n", current->cases[i]->plaintiff);
			printf("Defendant: %s\n", current->cases[i]->defendant);
			printf("Case Type: %s\n", current->cases[i]->caseType);
			printf("Beginning Date: %s\n", current->cases[i]->date);
			printf("Scheduled Hearing Date: %s\n", current->cases[i]->scheduled);
			printf("-----------------------------\n");
		}
		current = current->next;
	}
	return true;
}

/**
 * @brief Displays all legal cases sorted by case ID.
 *
 * This function reads all legal cases from a file, inserts them into a B+ Tree,
 * and displays them in sorted order using the B+ Tree structure.
 *
 * @return `true` if the operation completes successfully.
 */
bool sortByID() {
	clearScreen();
	FILE* file = fopen(FILE_NAME, "rb"); 

	LegalCase currentCase;
	BPlusTree tree = { NULL };  // B+ Tree
	int caseCount = 0;

	printf("\n===== Sort By ID =====\n");

	while (fread(&currentCase, sizeof(LegalCase), 1, file)) {
		LegalCase* newCase = (LegalCase*)malloc(sizeof(LegalCase));
		*newCase = currentCase;
		insert(&tree, currentCase.caseID, newCase);
		caseCount++;
	}
		printSortedCases(tree.root);

	fclose(file);
#ifndef UNIT_TESTING
	printf("Please any key to return Case Tracking Menu...");
	WAIT_FOR_KEY();
#endif
	return true;
}

//BFS ---------------------------------------------------------------

/** @brief Array of case type names for display purposes in graph algorithms. */
const char* caseNames[] = {
	"Criminal", "Civil", "Commercial", "Administrative",
	"Divorce", "Custody", "Traffic", "Dismissal",
	"Compensation", "Inheritance", "Title deed"
};

/**
 * @brief Node structure for graph adjacency list.
 * 
 * Represents a node in the adjacency list of a graph used for case type relationships.
 */
struct Node {
	CaseType caseType;      /**< The case type this node represents */
	struct Node* next;      /**< Pointer to the next node in the adjacency list */
};

/**
 * @brief Graph structure for representing case type relationships.
 * 
 * Represents a graph data structure used to model relationships between different case types.
 */
struct Graph {
	int numVertices;           /**< Number of vertices (case types) in the graph */
	struct Node** adjLists;    /**< Array of adjacency lists for each vertex */
	int* visited;              /**< Array to track visited vertices during traversal */
};

/**
 * @brief Creates a new node for the graph's adjacency list.
 *
 * This function allocates memory for a new node in the graph's adjacency list,
 * initializes it with the given case type, and sets the next pointer to NULL.
 * The node is used to represent a legal case type and the relationships between different cases.
 *
 * @param caseType The case type that this node will represent.
 * @return A pointer to the newly created node.
 */
struct Node* createNode(CaseType caseType) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	newNode->caseType = caseType;
	newNode->next = NULL;
	return newNode;
}

/**
 * @brief Creates a graph to represent relationships between case types.
 *
 * This function creates a new graph structure with a specified number of vertices (case types).
 * It initializes the adjacency list for each vertex and marks all vertices as unvisited.
 * The graph is represented by an adjacency list, where each vertex points to a linked list
 * of connected nodes.
 *
 * @param vertices The number of vertices (case types) in the graph.
 * @return A pointer to the newly created graph.
 */
struct Graph* createGraph(int vertices) {
	struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
	graph->numVertices = vertices;
	graph->adjLists = (struct Node**)malloc(vertices * sizeof(struct Node*)); 
	graph->visited = (int*)malloc(vertices * sizeof(int)); 

	for (int i = 0; i < vertices; i++) {
		graph->adjLists[i] = NULL;
		graph->visited[i] = 0;
	}
	return graph;
}

/**
 * @brief Adds an edge between two vertices in the graph.
 *
 * This function adds an undirected edge between two given vertices (case types) in the graph.
 * It creates a new node for each vertex and links it to the adjacency list of the other vertex.
 * This is done to represent a bidirectional relationship between two different case types.
 *
 * @param graph The graph to which the edge will be added.
 * @param src The source vertex representing the case type.
 * @param dest The destination vertex representing the related case type.
 */
void addEdge(struct Graph* graph, CaseType src, CaseType dest) {
	struct Node* newNode = createNode(dest);
	newNode->next = graph->adjLists[src];
	graph->adjLists[src] = newNode;

	newNode = createNode(src);
	newNode->next = graph->adjLists[dest];
	graph->adjLists[dest] = newNode;
}

/**
 * @brief Queue structure for BFS traversal.
 * 
 * Represents a queue data structure used for Breadth-First Search (BFS) traversal
 * in the case type graph.
 */
struct Queue {
	int items[NUM_CASE_TYPES];  /**< Array to store queue elements */
	int front;                  /**< Index of the front element */
	int rear;                   /**< Index of the rear element */
};

struct Queue* createQueue();
void enqueue(struct Queue* q, int);
int dequeue(struct Queue* q);
int isEmpty(struct Queue* q);

/**
 * @brief Implements Breadth-First Search (BFS) to explore related legal cases.
 *
 * This function performs a Breadth-First Search starting from the given case type.
 * It uses a queue to traverse the graph, visiting all case types that are directly or indirectly
 * related to the selected case type. The function also prints the related case types as they are visited.
 *
 * @param graph The graph representing relationships between case types.
 * @param startCaseType The starting case type for the BFS traversal.
 */
void BFS(struct Graph* graph, CaseType startCaseType) {
	struct Queue* q = createQueue();

	graph->visited[startCaseType] = 1;
	enqueue(q, startCaseType);

	printf("Selected Case %s:\n", caseNames[startCaseType]);
	printf("\nCases That May Be Related\n");
	printf("-----------------------------\n");

	while (!isEmpty(q)) {
		int currentCase = dequeue(q);
		struct Node* temp = graph->adjLists[currentCase];

		while (temp) {
			int adjCase = temp->caseType;

			if (graph->visited[adjCase] == 0) {
				printf("** %s\n", caseNames[adjCase]);
				graph->visited[adjCase] = 1;
				enqueue(q, adjCase);
			}
			temp = temp->next;
		}
	}
#ifndef UNIT_TESTING
	printf("\n\nPlease press any key to return to the Case Tracking Menu...");
	WAIT_FOR_KEY();
#endif

	for (int i = 0; i < graph->numVertices; i++) {
		graph->visited[i] = 0;
	}
}

/**
 * @brief Implements Depth-First Search (DFS) to explore related legal cases.
 *
 * This function performs a Depth-First Search starting from the given case type.
 * It uses recursion to traverse the graph, visiting all case types that are directly or indirectly
 * related to the selected case type. The function performs complete traversal of connected components.
 *
 * @param graph The graph representing relationships between case types.
 * @param startCaseType The starting case type for the DFS traversal.
 */
void DFS(struct Graph* graph, CaseType startCaseType) {
	graph->visited[startCaseType] = 1;
	printf("** %s\n", caseNames[startCaseType]);

	struct Node* temp = graph->adjLists[startCaseType];
	while (temp) {
		CaseType adjCase = temp->caseType;
		if (graph->visited[adjCase] == 0) {
			DFS(graph, adjCase);
		}
		temp = temp->next;
	}
}

/**
 * @brief Creates a queue to be used for BFS traversal.
 *
 * This function initializes a queue structure that is used to perform Breadth-First Search (BFS)
 * on the graph. The queue is implemented as an array, and front and rear indices are used to track
 * the elements in the queue.
 *
 * @return A pointer to the newly created queue.
 */
struct Queue* createQueue() {
	struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
	q->front = -1;
	q->rear = -1;
	return q;
}

/**
 * @brief Checks if the queue is empty.
 *
 * This function checks whether the queue is empty by determining if the rear index is -1.
 * It is used to verify whether there are any more elements left in the queue during BFS traversal.
 *
 * @param q The queue to be checked.
 * @return `1` if the queue is empty, otherwise `0`.
 */
int isEmpty(struct Queue* q) {
	return q->rear == -1;
}

/**
 * @brief Adds an element to the queue.
 *
 * This function adds a value to the end of the queue. If the queue is initially empty,
 * it also sets the front index to 0. The value is stored at the rear index, and the rear is incremented.
 *
 * @param q The queue to which the value will be added.
 * @param value The value to be added to the queue.
 */
void enqueue(struct Queue* q, int value) {
		if (q->front == -1)
			q->front = 0;
		q->rear++;
		q->items[q->rear] = value;
}

/**
 * @brief Removes and returns the front element from the queue.
 *
 * This function removes the front element from the queue and returns its value.
 * If the front exceeds the rear index, it resets the front and rear to indicate the queue is empty.
 *
 * @param q The queue from which the value will be removed.
 * @return The value removed from the front of the queue.
 */
int dequeue(struct Queue* q) {
	int item;
		item = q->items[q->front];
		q->front++;
		if (q->front > q->rear) {
			q->front = q->rear = -1;
		}
	return item;
}

/**
 * @brief Displays the "Cases That May Be Connected" menu to the user.
 *
 * This function creates a graph to represent the relationships between different case types,
 * adds edges between related case types, and displays a menu allowing the user to select a case type.
 * It then performs a BFS traversal starting from the selected case type, displaying all related cases.
 *
 * @return `true` if the operation completes successfully.
 */
bool casesThatMayBeConnectedMenu() {
	clearScreen();
	struct Graph* graph = createGraph(NUM_CASE_TYPES);

	addEdge(graph, Divorce, Custody);
	addEdge(graph, Divorce, Compensation);
	addEdge(graph, Inheritance, TitleDeed);
	addEdge(graph, Commercial, Civil);
	addEdge(graph, Criminal, Dismissal);
	addEdge(graph, Traffic, Criminal);

	int choice;
	printf(" ===== Cases That May Be Connected Menu =====\n");
	for (int i = 0; i < NUM_CASE_TYPES; i++) {
		printf("%d. %s\n", i, caseNames[i]);
	}
	printf("Please Enter The Number Next To Your Case: ");
	choice = getInput();

	if (choice >= 0 && choice < NUM_CASE_TYPES) {
		BFS(graph, (CaseType)choice);
	}
	return true;
}

// SCC Algorithm --------------------------------------------------------------------------------------------------

/** @brief Array of case types with their names for Strongly Connected Components (SCC) algorithm. */
CaseTypeForSCC CaseTypeSCC[] = {
	{0, "Administrative Cases"}, {1, "Cancellation Cases"}, {2, "Full Jurisdiction Cases"}, {3, "Expropriation Cases"},
	{4, "Civil Cases"},{5, "Divorce Cases"}, {6, "Alimony Cases"}, {7, "Inheritance Cases"},
	{8, "Commercial Cases"},{9, "Debt Cases"}, {10, "Bankruptcy Cases"}, {11, "Tort Cases"},
	{12, "Criminal Cases"},{13, "Compensation Cases"}, {14, "Insurance Cases"}, {15, "Civil Liability Cases"},
	{16, "Compensation Cases"},{17, "Non-pecuniary Compensation Cases "}, {18, "Pecuniary Compensation Cases"}, {19, "Bodily Injury Compensation Cases"},
	{20, "Custody Cases"},{21, "Child Support Cases"}, {22, "Parents Cases"}, {23, "Change Of Residence Cases"},
	{24, "Divorce Cases"},{25, "Custody Cases"},{26, "Alimony Cases"},{27, "Compensation Cases"},
	{28, "Dismissal Cases"},{29, "Unjust Termination Cases"}, {30, "Severance Pay Cases"}, {31, "Reemployment Cases"},
	{32, "Inheritance Cases"},{33, "Land Registration cases"}, {34, "Testament Annulment Cases"}, {35, "Rejection Inheritance Cases"},
	{36, "Title Deed Cases"},{37, "Border Dispute Cases"}, {38, "Corruption Allegations Cases"}, {39, "Faulty Registration Correction Cases"},
	{40, "Traffic Cases"},{41, "Non-pecuniary Compensation Cases "}, {42, "Pecuniary Compensation Cases"},{43, "Inheritance Cases"},
};

/** @brief Adjacency matrix for representing case type relationships in SCC algorithm. */
int adj[MAX][MAX];

/** @brief Discovery time array for SCC algorithm. */
int disc[MAX];

/** @brief Low link value array for SCC algorithm. */
int low[MAX];

/** @brief Stack membership tracking array for SCC algorithm. */
int stackMember[MAX];

/** @brief Stack array for SCC algorithm. */
int st[MAX];

/** @brief Stack top index for SCC algorithm. */
int top = -1;

/** @brief Time counter for tracking discovery order in SCC algorithm. */
int timeSCC = 0;

/** @brief Counter for number of strongly connected components found. */
int sccCount = 0;

/**
 * @brief Adds an edge between two nodes in the adjacency matrix representing case relationships.
 *
 * This function sets the value in the adjacency matrix to indicate an edge (relationship) between
 * two vertices representing different types of cases. This helps in representing which cases are
 * related to each other in the graph.
 *
 * @param u The source vertex.
 * @param v The destination vertex.
 */
void addEdge(int u, int v) {
	adj[u][v] = 1;
}

/**
 * @brief Displays the "Cases That May Arise" menu to the user.
 *
 * This function sets up the adjacency matrix by adding edges between related case types.
 * It then presents a menu that allows the user to choose a case type, and based on the user's
 * selection, it displays all other related case types. The relationships are represented in the
 * adjacency matrix, which helps determine the possible related cases that may arise.
 *
 * @return `true` if the operation completes successfully.
 */
bool casesThatMayAriseMenu() {

	clearScreen();
	addEdge(0, 1);
	addEdge(0, 2);
	addEdge(0, 3);
	addEdge(4, 5);  
	addEdge(4, 6);  
	addEdge(4, 7);  
	addEdge(8, 9);
	addEdge(8, 10);
	addEdge(8, 11);
	addEdge(12, 13);
	addEdge(12, 14);
	addEdge(12, 15);
	addEdge(16, 17);
	addEdge(16, 18);
	addEdge(16, 19);
	addEdge(20, 21);
	addEdge(20, 22);
	addEdge(20, 23);
	addEdge(24, 25);
	addEdge(24, 26);
	addEdge(24, 27);
	addEdge(28, 29);
	addEdge(28, 30);
	addEdge(28, 31);
	addEdge(32, 33);
	addEdge(32, 34);
	addEdge(32, 35);
	addEdge(36, 37);
	addEdge(36, 38);
	addEdge(36, 39);
	addEdge(40, 41);
	addEdge(40, 42);
	addEdge(40, 43);
	printf("===== Cases That May Arise Menu =====\n\n");

	printf("1-) %s\n", CaseTypeSCC[0].name);
	printf("2-) %s\n", CaseTypeSCC[4].name);
	printf("3-) %s\n", CaseTypeSCC[8].name);
	printf("4-) %s\n", CaseTypeSCC[12].name);
	printf("5-) %s\n", CaseTypeSCC[16].name);
	printf("6-) %s\n", CaseTypeSCC[20].name);
	printf("7-) %s\n", CaseTypeSCC[24].name);
	printf("8-) %s\n", CaseTypeSCC[28].name);
	printf("9-) %s\n", CaseTypeSCC[32].name);
	printf("10-) %s\n", CaseTypeSCC[36].name);
	printf("11-) %s\n", CaseTypeSCC[40].name);

	int caseChoice;
	printf("Please Make Your Choice (1-11): ");
	caseChoice = getInput();

	if (caseChoice >= 1 && caseChoice < 12) {
		printf("Selected Case Type: %s\n\n", CaseTypeSCC[caseChoice*4 -4].name);

		for (int i = caseChoice*4 -3; i < MAX; i++) {
			if (disc[i] / MAX == disc[caseChoice] / MAX && i != caseChoice*4 -4) {
				
				if (i % 4 == 0)
				{
					break;
				}
				printf("- %s\n", CaseTypeSCC[i].name);
			}
		}
	}else {printf("Invalid choice.\n");}
#ifndef UNIT_TESTING
	printf("\n\nPlease press any key to return to the Case Tracking Menu...");
	WAIT_FOR_KEY();
#endif

	return true;
}

/**
 * @brief Creates a document for a specific legal case by taking additional details from the user.
 *
 * This function allows the user to create a document for a specific legal case by taking the case ID
 * as input. It searches for the specified case in the file, and if found, displays the case details.
 * The user is then prompted to enter details such as the winner, loser, decision, and sentence for
 * the case. These details are then saved to a separate document file for future reference.
 *
 * @return `true` if the document is successfully created.
 */
bool createDocument()
{
	clearScreen();
	FILE* file = fopen(FILE_NAME, "rb"); 

	LegalCase currentCase;
	CaseNode* head = NULL; 
	CaseNode* currentNode = NULL;
	int caseCount = 0;

	while (fread(&currentCase, sizeof(LegalCase), 1, file)) {
		appendNode(&head, currentCase);
		caseCount++;
	}

	currentNode = head;
	printf("\n===== Current Cases =====\n");
	while (currentNode != NULL) {
		printCase(currentNode); 
		currentNode = currentNode->next;
	}

	int id;
	printf("Enter Case ID to create a document for: ");
	scanf("%d", &id);

	rewind(file); 
	LegalCase selectedCase;
	bool found = false;

	while (fread(&selectedCase, sizeof(LegalCase), 1, file)) {
		if (selectedCase.caseID == id) {
			found = true;
			break;
		}
	}

	fclose(file);

	if (!found) {
		printf("Case ID not found!\n");
#ifndef UNIT_TESTING
		printf("Press any key to return to the menu...");
		GETCHAR_IF_NOT_TESTING();
#endif
		return false;
	}

	clearScreen();
	printf("\n===== Selected Case =====\n");
	printf("Case ID: %d\n", selectedCase.caseID);
	printf("Case Title: %s\n", selectedCase.caseTitle);
	printf("Plaintiff: %s\n", selectedCase.plaintiff);
	printf("Defendant: %s\n", selectedCase.defendant);
	printf("Case Type: %s\n", selectedCase.caseType);
	printf("Beginning Date: %s\n", selectedCase.date);
	printf("Scheduled Hearing Date: %s\n", selectedCase.scheduled);
	printf("-----------------------------\n");

	char winner[100], loser[100], decision[200], sentence[200];

	printf("Winner: ");
	scanf(" %[^\n]%*c", winner);

	printf("Loser: ");
	scanf(" %[^\n]%*c", loser);

	printf("Decision: ");
	scanf(" %[^\n]%*c", decision);

	printf("Sentence: ");
	scanf(" %[^\n]%*c", sentence);

	FILE* docFile = fopen("documents.bin", "ab");

	fprintf(docFile, "Case ID: %d\n", selectedCase.caseID);
	fprintf(docFile, "Case Title: %s\n", selectedCase.caseTitle);
	fprintf(docFile, "Plaintiff: %s\n", selectedCase.plaintiff);
	fprintf(docFile, "Defendant: %s\n", selectedCase.defendant);
	fprintf(docFile, "Winner: %s\n", winner);
	fprintf(docFile, "Loser: %s\n", loser);
	fprintf(docFile, "Decision: %s\n", decision);
	fprintf(docFile, "Sentence: %s\n", sentence);
	fprintf(docFile, "-----------------------------\n");

	fclose(docFile);

	printf("Document created successfully!\n");
#ifndef UNIT_TESTING
	printf("Press any key to return to the menu...");
	GETCHAR_IF_NOT_TESTING();
#endif
	return true;
}

/**
 * @brief Displays the Documents Menu and handles user input for different document-related actions.
 *
 * This function displays a menu with options related to managing documents. It allows the user to
 * choose between viewing all documents, searching for a document by title, searching by case ID, or exiting.
 * Depending on the user's selection, it calls the appropriate functions.
 *
 * @return `true` when the user exits the menu.
 */
bool documents()
{
	int choice;
	do
	{
		clearScreen();
		printf("\n===== Case Tracking Menu =====\n");
		printf("1. All Documents\n");
		printf("2. Searching With Case Title \n");
		printf("3. Searching With Id\n");
		printf("4. Exit\n");
		printf("\nEnter your choice: ");
		choice = getInput();

		switch (choice) {case 1:allDocuments();break;case 2:searchingWithCaseTitle();break;case 3:searchByID();break;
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
 * @brief Displays all the documents stored in the system.
 *
 * This function reads all the documents from the "documents.bin" file and prints their content to the screen.
 * It is used to provide an overview of all documents in the system for the user. If no documents are found,
 * it notifies the user accordingly.
 *
 * @return `true` after displaying all the documents.
 */
bool allDocuments()
{
	clearScreen();

	FILE* docFile = fopen("documents.bin", "rb");

	printf("\n===== All Documents =====\n");

	char line[256];
	bool isEmpty = true;

	while (fgets(line, sizeof(line), docFile)) {
		printf("%s", line);
		isEmpty = false;
	}

	fclose(docFile);

#ifndef UNIT_TESTING
	printf("\nPress any key to return to the menu...");
	WAIT_FOR_KEY();
#endif
	return true;
}

/**
 * @brief Computes the Longest Prefix Suffix (LPS) array for KMP pattern matching.
 *
 * This function computes the LPS array used in the KMP (Knuth-Morris-Pratt) pattern matching algorithm.
 * The LPS array stores the length of the longest prefix that is also a suffix for each substring of the pattern.
 *
 * @param pattern The pattern for which the LPS array is computed.
 * @param M The length of the pattern.
 * @param lps Pointer to the array where the LPS values will be stored.
 * @return Always returns 1.
 */
int computeLPSArray(const char* pattern, int M, int* lps) {
	// Handle empty pattern case
	if (M == 0 || lps == NULL) {
		return 1;
	}
	
	int len = 0;
	lps[0] = 0;
	int i = 1;

	while (i < M) {
		if (pattern[i] == pattern[len]) {
			len++;
			lps[i] = len;
			i++;
		}
		else {
			if (len != 0) {
				len = lps[len - 1];
			}
			else {
				lps[i] = 0;
				i++;
			}
		}
	}
	return 1;
}

/**
 * @brief Searches for a pattern in the given text using the KMP algorithm.
 *
 * This function implements the Knuth-Morris-Pratt (KMP) algorithm to search for a given pattern in a text.
 * It uses the LPS array to ensure that the search is performed efficiently, minimizing redundant comparisons.
 *
 * @param pattern The pattern to search for.
 * @param text The text in which to search for the pattern.
 * @return `true` if the pattern is found in the text, otherwise `false`.
 */
bool KMPSearch(const char* pattern, const char* text) {
	int M = strlen(pattern);
	int N = strlen(text);
	
	// Handle empty pattern case - empty pattern matches any string
	if (M == 0) {
		return true;
	}
	
	int* lps = (int*)malloc(M * sizeof(int));
	if (lps == NULL) {
		// LCOV_EXCL_START - Memory allocation failure is extremely difficult to test
		// This is a defensive check that would require system-level memory exhaustion
		// or specialized memory allocation mocking frameworks to test reliably
		
		// LCOV_EXCL_STOP
	}

	computeLPSArray(pattern, M, lps);

	int i = 0;  
	int j = 0; 

	while (i < N) {
		if (pattern[j] == text[i]) {
			j++;
			i++;
		}

		if (j == M) {
			free(lps); 
			return true; }
		
		else if (i < N && pattern[j] != text[i]) {if (j != 0) {j = lps[j - 1];}else {i++;
			
				
			
			
			}
		}
	}free(lps);return false;

}

/**
 * @brief Searches for a document by its title using the KMP string matching algorithm.
 *
 * This function prompts the user to enter a case title to search for. It reads through each line
 * of the "documents.bin" file to find matches with the given title using the KMP algorithm for pattern matching.
 * If a matching document is found, the function prints the document details. If no matches are found,
 * it notifies the user.
 *
 * @return `true` after completing the search.
 */
bool searchingWithCaseTitle() {
	clearScreen();
	FILE* file = fopen("documents.bin", "rb");

	char searchTitle[100];
	printf("Enter the Case Title to search: ");
	scanf(" %[^\n]%*c", searchTitle);

	char line[256];
	bool found = false;

	printf("\n===== Search Results =====\n");

	while (fgets(line, sizeof(line), file)) {
		if (strstr(line, "Case Title:") != NULL) {

			char* title = strstr(line, ": ") + 2;
			if (KMPSearch(searchTitle, title)) {

				printf("%s", line); 
				for (int i = 0; i < 6; i++) { 
					fgets(line, sizeof(line), file);
					printf("%s", line);
				}
				printf("-----------------------------\n");
				found = true;
			}
		}
	}
	fclose(file);
#ifndef UNIT_TESTING
	printf("Press any key to return to the menu...");
	GETCHAR_IF_NOT_TESTING();
#endif
	return true;
}

HashTableEntry* hashTable[TABLE_SIZE] = { NULL };

/**
 * @brief Hash function to calculate the index for a given case ID.
 *
 * This function calculates the hash index for a given case ID using modulo operation.
 * It is used to determine the appropriate index in the hash table where the case data should be stored.
 *
 * @param caseID The case ID to be hashed.
 * @return The hash index within the bounds of the hash table size.
 */
unsigned int hash(int caseID) {
	return caseID % TABLE_SIZE;
}

/**
 * @brief Inserts a new case into the hash table.
 *
 * This function inserts a new case into the hash table by creating a new hash table entry.
 * The entry is inserted at the appropriate index using the chaining method to handle collisions.
 * If multiple entries exist at the same index, the new entry is added to the beginning of the linked list.
 *
 * @param newCase The legal case to be inserted into the hash table.
 */
void insertIntoHashTable(LegalCase newCase) {
	unsigned int index = hash(newCase.caseID);
	HashTableEntry* newEntry = (HashTableEntry*)malloc(sizeof(HashTableEntry));
	newEntry->caseID = newCase.caseID;
	newEntry->caseData = newCase;
	newEntry->next = hashTable[index];
	hashTable[index] = newEntry;
}

/**
 * @brief Searches for a case in the hash table by case ID.
 *
 * This function searches the hash table for a case with the given case ID.
 * It traverses the linked list at the hashed index to find the matching entry.
 * If found, it returns a pointer to the case data. If not found, it returns `NULL`.
 *
 * @param caseID The ID of the case to search for.
 * @return A pointer to the found legal case, or `NULL` if not found.
 */
LegalCase* searchInHashTable(int caseID) {
	unsigned int index = hash(caseID);
	HashTableEntry* entry = hashTable[index];

	while (entry != NULL) {
		if (entry->caseID == caseID) {
			return &entry->caseData; 
		}
		entry = entry->next;
	}

	return NULL;
}

/**
 * @brief Deletes a case from the hash table by case ID.
 *
 * This function searches for a case with the given ID in the hash table and deletes it if found.
 * It handles linked list re-linking to maintain the chain after deletion.
 * If the case is found, it is removed from the list, and memory is deallocated.
 * If the case is not found, a message is printed to indicate this.
 *
 * @param caseID The ID of the case to be deleted from the hash table.
 */
void deleteFromHashTable(int caseID) {
	unsigned int index = hash(caseID);
	HashTableEntry* entry = hashTable[index];
	HashTableEntry* prev = NULL;

	while (entry != NULL) {
		if (entry->caseID == caseID) {
			if (prev == NULL) {
				hashTable[index] = entry->next;
			}
			else {
				prev->next = entry->next;
			}
			free(entry);
			printf("Case ID %d deleted from hash table.\n", caseID);
			return;
		}
		prev = entry;
		entry = entry->next;
	}

	printf("Case ID %d not found in hash table.\n", caseID);
}

/**
 * @brief Searches for a legal case by its case ID.
 *
 * This function searches for a legal case using the provided case ID. It first searches in the hash table.
 * If the case is not found in the hash table, it proceeds to search in the case file ("cases.bin").
 * If the case is found, it displays the details to the user. If not found in both locations, it notifies the user.
 *
 * @return `true` when the search operation is complete.
 */
bool searchByID() {
	clearScreen();
	int id;
	printf("Enter Case ID to search: ");
	scanf("%d", &id);

	LegalCase* foundCase = searchInHashTable(id);
	if (foundCase != NULL) {
		printf("\n===== Case Found in Hash Table =====\n");
		printf("Case ID: %d\n", foundCase->caseID);
		printf("Case Title: %s\n", foundCase->caseTitle);
		printf("Plaintiff: %s\n", foundCase->plaintiff);
		printf("Defendant: %s\n", foundCase->defendant);
		printf("Case Type: %s\n", foundCase->caseType);
		printf("Date of Opening: %s\n", foundCase->date);
		printf("Scheduled Hearing Date: %s\n", foundCase->scheduled);
	}
	else {
		FILE* file = fopen(FILE_NAME, "rb");
		LegalCase currentCase;
		bool found = false;

		while (fread(&currentCase, sizeof(LegalCase), 1, file)) {
			if (currentCase.caseID == id) {
				found = true;
				printf("\n===== Case Found in File =====\n");
				printf("Case ID: %d\n", currentCase.caseID);
				printf("Case Title: %s\n", currentCase.caseTitle);
				printf("Plaintiff: %s\n", currentCase.plaintiff);
				printf("Defendant: %s\n", currentCase.defendant);
				printf("Case Type: %s\n", currentCase.caseType);
				printf("Date of Opening: %s\n", currentCase.date);
				printf("Scheduled Hearing Date: %s\n", currentCase.scheduled);
				break;
			}
		}

		fclose(file);

		if (!found) {
			printf("Case ID %d not found in both hash table and file.\n", id);

		}
	}

#ifndef UNIT_TESTING
	printf("Press any key to return to Case Tracking Menu...");
	WAIT_FOR_KEY();
#endif
	return true;
}

/**
 * @brief Creates a new MinHeapNode.
 *
 * This function allocates memory for a new MinHeapNode and initializes it with the given character data and frequency.
 * The left and right children of the node are set to NULL. The node is used in constructing Huffman Trees.
 *
 * @param data The character data represented by the node.
 * @param freq The frequency of occurrence of the character.
 * @return A pointer to the newly created MinHeapNode.
 */
struct MinHeapNode* newNode(char data, unsigned freq) {
	struct MinHeapNode* temp = (struct MinHeapNode*)malloc(sizeof(struct MinHeapNode));
	temp->left = temp->right = NULL;
	temp->data = data;
	temp->freq = freq;
	return temp;
}

/**
 * @brief Creates a MinHeap with a specified capacity.
 *
 * This function allocates memory for a MinHeap structure and initializes its size, capacity,
 * and an array to hold pointers to MinHeapNode elements. The MinHeap is used in the Huffman encoding process.
 *
 * @param capacity The maximum capacity of the MinHeap.
 * @return A pointer to the newly created MinHeap.
 */
struct MinHeap* createMinHeap(unsigned capacity) {
	struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
	minHeap->size = 0;
	minHeap->capacity = capacity;
	minHeap->array = (struct MinHeapNode**)malloc(minHeap->capacity * sizeof(struct MinHeapNode*));
	return minHeap;
}

/**
 * @brief Swaps two MinHeapNodes.
 *
 * This function swaps the positions of two MinHeapNode pointers in a MinHeap.
 * It is used during heap operations to maintain the heap property.
 *
 * @param a A pointer to the first MinHeapNode.
 * @param b A pointer to the second MinHeapNode.
 */
void swapMinHeapNode(struct MinHeapNode** a, struct MinHeapNode** b) {
	struct MinHeapNode* t = *a;
	*a = *b;
	*b = t;
}

/**
 * @brief Maintains the MinHeap property by heapifying at a given index.
 *
 * This function ensures that the MinHeap property is maintained starting from a specified index.
 * It compares the node with its children and performs swaps if necessary.
 * The function is called recursively to ensure the entire heap satisfies the property.
 *
 * @param minHeap A pointer to the MinHeap to be heapified.
 * @param idx The index at which heapification starts.
 */
void minHeapify(struct MinHeap* minHeap, int idx) {
	int smallest = idx;
	int left = 2 * idx + 1;
	int right = 2 * idx + 2;

	if (left < minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
		smallest = left;

	if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
		smallest = right;

	if (smallest != idx) {
		swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
		minHeapify(minHeap, smallest);
	}
}

/**
 * @brief Checks if the MinHeap contains only one element.
 *
 * This function returns `true` if the size of the MinHeap is one, indicating that there is only one node left.
 * This is useful in the Huffman Tree construction process.
 *
 * @param minHeap A pointer to the MinHeap.
 * @return `1` if the size of the MinHeap is one, otherwise `0`.
 */
int isSizeOne(struct MinHeap* minHeap) {
	return (minHeap->size == 1);
}

/**
 * @brief Extracts the minimum frequency node from the MinHeap.
 *
 * This function extracts and returns the node with the smallest frequency from the MinHeap.
 * After extracting the node, it heapifies the MinHeap to maintain the heap property.
 *
 * @param minHeap A pointer to the MinHeap.
 * @return A pointer to the extracted MinHeapNode.
 */
struct MinHeapNode* extractMin(struct MinHeap* minHeap) {
	struct MinHeapNode* temp = minHeap->array[0];
	minHeap->array[0] = minHeap->array[minHeap->size - 1];
	--minHeap->size;
	minHeapify(minHeap, 0);
	return temp;
}

/**
 * @brief Inserts a new node into the MinHeap.
 *
 * This function inserts a new MinHeapNode into the MinHeap, ensuring that the MinHeap property is maintained.
 * The new node is placed in the appropriate position based on its frequency.
 *
 * @param minHeap A pointer to the MinHeap.
 * @param minHeapNode A pointer to the MinHeapNode to be inserted.
 */
void insertMinHeap(struct MinHeap* minHeap, struct MinHeapNode* minHeapNode) {
	++minHeap->size;
	int i = minHeap->size - 1;

	while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq) {
		minHeap->array[i] = minHeap->array[(i - 1) / 2];
		i = (i - 1) / 2;
	}
	minHeap->array[i] = minHeapNode;
}

/**
 * @brief Prints the Huffman codes for each character in the Huffman Tree.
 *
 * This function traverses the Huffman Tree and prints the Huffman code for each character.
 * The codes are represented as binary values, and the function uses recursion to traverse the tree.
 *
 * @param root A pointer to the root of the Huffman Tree.
 * @param arr An array to store the Huffman code during traversal.
 * @param top The current depth in the tree, used to track the position in the code array.
 */
void printCodes(struct MinHeapNode* root, int arr[], int top) {
	if (root->left) {
		arr[top] = 0;
		printCodes(root->left, arr, top + 1);
	}

	if (root->right) {
		arr[top] = 1;
		printCodes(root->right, arr, top + 1);
	}

	if (!(root->left) && !(root->right)) {
		printf("%c: ", root->data);
		for (int i = 0; i < top; ++i)
			printf("%d", arr[i]);
		printf("\n");
	}
}

/**
 * @brief Builds a MinHeap from given character data and frequencies.
 *
 * This function creates a MinHeap and initializes it with nodes containing the given characters and their frequencies.
 * It then heapifies the MinHeap to ensure that it satisfies the heap property.
 *
 * @param data An array of characters.
 * @param freq An array of frequencies corresponding to each character.
 * @param size The number of characters.
 * @return A pointer to the newly created MinHeap.
 */
struct MinHeap* buildMinHeap(char data[], int freq[], int size) {
	struct MinHeap* minHeap = createMinHeap(size);
	for (int i = 0; i < size; ++i)
		minHeap->array[i] = newNode(data[i], freq[i]);
	minHeap->size = size;
	for (int i = (minHeap->size - 1) / 2; i >= 0; --i)
		minHeapify(minHeap, i);
	return minHeap;
}

/**
 * @brief Builds a Huffman Tree from given character data and frequencies.
 *
 * This function constructs a Huffman Tree by repeatedly extracting the two nodes with the smallest frequency
 * from the MinHeap and combining them into a new node until only one node remains. The final node represents
 * the root of the Huffman Tree.
 *
 * @param data An array of characters.
 * @param freq An array of frequencies corresponding to each character.
 * @param size The number of characters.
 * @return A pointer to the root of the newly created Huffman Tree.
 */
struct MinHeapNode* buildHuffmanTree(char data[], int freq[], int size) {
	struct MinHeapNode* left, * right, * top;
	struct MinHeap* minHeap = buildMinHeap(data, freq, size);

	while (!isSizeOne(minHeap)) {
		left = extractMin(minHeap);
		right = extractMin(minHeap);

		top = newNode('$', left->freq + right->freq);
		top->left = left;
		top->right = right;
		insertMinHeap(minHeap, top);
	}

	return extractMin(minHeap);
}

/**
 * @brief Generates and prints Huffman codes for given characters and their frequencies.
 *
 * This function builds a Huffman Tree from the given character data and frequencies, and then prints
 * the Huffman codes for each character by traversing the tree.
 *
 * @param data An array of characters.
 * @param freq An array of frequencies corresponding to each character.
 * @param size The number of characters.
 */
void HuffmanCodes(char data[], int freq[], int size) {
	struct MinHeapNode* root = buildHuffmanTree(data, freq, size);
	int arr[MAX_TREE_HT], top = 0;
	printCodes(root, arr, top);
}

/** @brief Huffman codes, indexed by byte value. Filled by buildPasswordCodes(). */
HuffmanCode huffmanCodes[256];

/**
 * @brief Generates Huffman codes for the given characters.
 *
 * This function generates Huffman codes for the characters in the input string `str`. It uses a simple
 * approach to generate a code for each character, and stores the generated codes in the `huffmanCodes` array.
 * Each character in the input string is assigned a unique Huffman code, which can be used for encoding purposes.
 *
 * @param str A pointer to the string of characters for which Huffman codes are to be generated.
 * @param size The number of characters in the input string.
 */
void generateHuffmanCodes(char* str, int size) {
	for (int i = 0; i < size; ++i) {
		sprintf(huffmanCodes[(unsigned char)str[i]].code, "110%d", i % 2); 
	}
}

/**
 * @brief Stores the code of every leaf of a Huffman Tree in the `huffmanCodes` array and frees the tree.
 *
 * @param node The current node of the tree.
 * @param code The path from the root to this node, as '0' and '1' characters.
 * @param depth The length of that path.
 */
static void storeCodes(struct MinHeapNode* node, char code[], int depth) {
	if (!node->left && !node->right) {
		HuffmanCode* entry = &huffmanCodes[(unsigned char)node->data];
		code[depth] = '\0';
		entry->character = node->data;
		strcpy(entry->code, code);
	}
	else {
		code[depth] = '0';
		storeCodes(node->left, code, depth + 1);
		code[depth] = '1';
		storeCodes(node->right, code, depth + 1);
	}
	free(node);
}

/**
 * @brief Builds the Huffman codes used for passwords.
 *
 * Every byte value gets a code, so no character of a password is ignored. Letters and digits have higher
 * frequencies and so shorter codes. The frequencies must stay fixed: saved passwords can only be matched
 * with the codes they were written with.
 */
static void buildPasswordCodes() {
	const char* common = "etaoinshrdlcumwfgypbvkjxqz0123456789ETAOINSHRDLCUMWFGYPBVKJXQZ";
	const int commonCount = (int)strlen(common);
	char data[255], code[MAX_CODE_LENGTH];
	int freq[255];

	for (int i = 0; i < 255; ++i) {
		data[i] = (char)(i + 1);
		freq[i] = 1;
	}
	for (int i = 0; i < commonCount; ++i) {
		freq[(unsigned char)common[i] - 1] = commonCount - i + 1;
	}
	storeCodes(buildHuffmanTree(data, freq, 255), code, 0);
}

/**
 * @brief Encodes a given password using Huffman codes.
 *
 * This function replaces each byte of the password with its Huffman code. The codes are built on first use.
 *
 * @param password A pointer to the password string that needs to be encoded.
 * @param encodedPassword A pointer to the output string. MAX_ENCODED_LENGTH bytes are enough for a
 * password of up to 49 bytes.
 */
void encodePassword(const char* password, char* encodedPassword) {
	static bool codesReady = false;
	if (!codesReady) {
		buildPasswordCodes();
		codesReady = true;
	}

	encodedPassword[0] = '\0';
	for (size_t i = 0; i < strlen(password); ++i) {
		strcat(encodedPassword, huffmanCodes[(unsigned char)password[i]].code);
	}
}

/**
 * @brief Registers a new user by storing their username and encoded password.
 *
 * This function prompts the user for a username and password, encodes the password using Huffman encoding,
 * and stores the username and encoded password in a file ("user_data.huff").
 *
 * @return `true` if the user is successfully registered.
 */
bool registerUser() {
	char username[50], password[50], encodedPassword[MAX_ENCODED_LENGTH];

	clearScreen();
	printf("\n--- Register ---\n");
	printf("Enter username: ");
	scanf("%49s", username);
	printf("Enter password: ");
	scanf("%49s", password);

	encodePassword(password, encodedPassword);

	FILE* fp = fopen("user_data.huff", "ab");

	fprintf(fp, "%s:%s\n", username, encodedPassword);  
	fclose(fp);

	printf("User registered successfully!\n");
#ifndef UNIT_TESTING
	printf("Please press any key to return to the User Authentication Menu...");
	WAIT_FOR_KEY();
#endif
	return true;
}

/**
 * @brief Authenticates a user by comparing the provided credentials with stored data.
 *
 * This function prompts the user for a username and password, encodes the password, and then compares
 * the encoded credentials with the stored records in "user_data.huff". If a match is found, the user is logged in successfully.
 *
 * @return `true` if the login is successful, otherwise `false`.
 */
bool loginUser() {
	char username[50], password[50], encodedPassword[MAX_ENCODED_LENGTH];
	char line[MAX_ENCODED_LENGTH + 64];
	int found = 0;

	clearScreen();
	printf("\n--- Login ---\n");
	printf("Enter username: ");
	scanf("%49s", username);
	printf("Enter password: ");
	scanf("%49s", password);

	encodePassword(password, encodedPassword);
	FILE* fp = fopen("user_data.huff", "rb");

	// No file yet means that nobody has registered.
	while (fp != NULL && fgets(line, sizeof(line), fp) != NULL) {
		line[strcspn(line, "\r\n")] = '\0';
		char* separator = strrchr(line, ':');
		if (separator == NULL) {
			continue;
		}
		*separator = '\0';
		if (strcmp(username, line) == 0 && strcmp(encodedPassword, separator + 1) == 0) {
			found = 1;
			break;
		}
	}
	if (fp != NULL) {
		fclose(fp);
	}

	if (found) {
		printf("Login successful!\n");
#ifndef UNIT_TESTING
		printf("Please press any key to return to the  Menu...");
		WAIT_FOR_KEY();
#endif
		return true;;  }
	
	else {
		printf("Login failed!\n");
#ifndef UNIT_TESTING
		printf("\n\nPlease press any key to return to the User Authentication Menu...");
		WAIT_FOR_KEY();
#endif
		return false; }return true;
	
	

}

/**
 * @brief Main entry point for the user authentication system.
 *
 * This function displays the main entry menu for the user authentication system, allowing users to
 * register, log in, or exit the system. Based on user input, it calls the appropriate functions
 * (`registerUser`, `loginUser`, or `mainMenu`). The loop continues until the user chooses to exit.
 *
 * @return `true` if the operation completes successfully.
 */
bool mainEntry() {
	int choice;

	do {
		clearScreen();
		printf("\n===== User Authentication System =====\n");
		printf("1. Register\n");
		printf("2. Login\n");
		printf("3. Exit\n");
		printf("\nEnter your choice: ");
		choice = getInput();

		switch (choice) {case 1:registerUser();break;case 2:if (loginUser()) {mainMenu();}break;
	
		case 3:
			printf("Exiting...\n");
			break;
		default:
			// Invalid choice - silently ignore in both test and normal modes
			break;
		}
	} while (choice != 3);  

	return true;
}

/**
 * @brief Reads the output from a file and stores it in a buffer.
 *
 * This function reads the contents of a file specified by the `outputFilePath` parameter and stores
 * it in the provided buffer. It replaces any form feed characters (`\f`) with an empty character.
 * The function ensures the buffer is null-terminated for proper string handling.
 *
 * @param outputFilePath A pointer to the path of the file to be read.
 * @param buffer A pointer to the buffer where the file content will be stored.
 * @param bufferSize The size of the buffer.
 * @return Always returns `0`.
 */
int readOutput(const char* outputFilePath, char* buffer, size_t bufferSize) {
	FILE* fileoutput = fopen(outputFilePath, "rb");

	size_t charsRead = fread(buffer, sizeof(char), bufferSize - 1, fileoutput);
	fclose(fileoutput);
	buffer[charsRead] = '\0';

	char* src = buffer;
	char* dst = buffer;

	while (*src) {
		if (*src != '\f') {
			*dst++ = *src;
		}
		src++;
	}

	*dst = '\0';
	return 0;
}

/**
 * @brief Performs XOR operation on two pointers to obtain a combined address.
 *
 * This function takes two pointers (`a` and `b`) and returns the XOR of their addresses.
 * It is used in the implementation of a doubly linked list with a single pointer (`both` field)
 * to store addresses, effectively reducing the memory footprint.
 *
 * @param a Pointer to the first `PlaintiffNode`.
 * @param b Pointer to the second `PlaintiffNode`.
 * @return The XOR result of the two pointers.
 */
PlaintiffNode* XOR(PlaintiffNode* a, PlaintiffNode* b) {
	return (PlaintiffNode*)((uintptr_t)(a) ^ (uintptr_t)(b));
}

/**
 * @brief Adds a new plaintiff node to the XOR linked list.
 *
 * This function adds a new plaintiff node containing `LegalCase` data to the beginning of the XOR linked list.
 * It updates the `both` pointers of the nodes accordingly to maintain the XOR list property.
 *
 * @param head A pointer to the head of the XOR linked list.
 * @param data The legal case data to be added to the new node.
 */
void addPlaintiffNode(PlaintiffNode** head, LegalCase data) {
	PlaintiffNode* newNode = (PlaintiffNode*)malloc(sizeof(PlaintiffNode));
	newNode->data = data;
	newNode->both = *head;

	if (*head != NULL) {
		(*head)->both = XOR(newNode, (*head)->both);
	}
	*head = newNode;
}

/**
 * @brief Prints the details of a plaintiff node.
 *
 * This function prints the case ID and the plaintiff name of the given plaintiff node.
 * It is used to display the details of each plaintiff in the XOR linked list.
 *
 * @param node A pointer to the `PlaintiffNode` to be printed.
 */
void printPlaintiff(PlaintiffNode* node) {
	printf("Case ID: %d\n", node->data.caseID);
	printf("Plaintiff: %s\n", node->data.plaintiff);
	printf("-----------------------------\n");
}

/**
 * @brief Displays all plaintiffs in the XOR linked list.
 *
 * This function reads all plaintiffs from the `cases.bin` file and adds them to an XOR linked list.
 * It allows the user to navigate through the list of plaintiffs using the options 'P' for previous,
 * 'N' for next, and 'Q' to quit. The function provides an interactive way to view all plaintiffs stored in the system.
 *
 * @return `true` when the operation completes successfully.
 */
bool displayPlaintiffs() {
	clearScreen();
	FILE* file = fopen(FILE_NAME, "rb");

	LegalCase currentCase;
	PlaintiffNode* head = NULL;

	while (fread(&currentCase, sizeof(LegalCase), 1, file)) {
		if (strlen(currentCase.plaintiff) > 0) {  
			addPlaintiffNode(&head, currentCase);
		}
	}
	fclose(file);

	PlaintiffNode* current = head;
	PlaintiffNode* prev = NULL;
	PlaintiffNode* next = NULL; 

	char choice;
	while (1) {
		clearScreen();
		printPlaintiff(current);  

		printf("Options:\n");
		if (XOR(prev, current->both) != NULL) {
			printf("P - Previous plaintiff\n");
		}
		if (XOR(next, current->both) != NULL) {
			printf("N - Next plaintiff\n");
		}
		printf("Q - Quit\n");
		printf("Enter your choice: ");
		scanf(" %c", &choice);

		if (choice == 'P' || choice == 'p') {
			next = current;
			current = XOR(prev, current->both);
			prev = next;
		}
		else if (choice == 'N' || choice == 'n') {
			prev = current;
			current = XOR(next, current->both);
			next = prev;
		}
		else if (choice == 'Q' || choice == 'q') {
			break;}
		
		else {
			// Invalid choice - silently ignore in both test and normal modes
		}
	}

	return true;
}

//Eger hoca g�rmek isterse
//void printHashTable() {
//	printf("\nHash Table:\n");
//	for (int i = 0; i < TABLE_SIZE; i++) {
//		if (hashTableProbing[i] != -1) {
//			printf("Index %d: Case ID %d\n", i, hashTableProbing[i]);
//		}
//		else {
//			printf("Index %d: Empty\n", i);
//		}
//	}
//}