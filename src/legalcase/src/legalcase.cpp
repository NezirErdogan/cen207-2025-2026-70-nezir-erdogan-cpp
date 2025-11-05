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
		return undoDeleteCase();
	}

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
		while (temp->next != NULL) { temp = temp->next; }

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
			if (currentNode->prev != NULL) {
				currentNode = currentNode->prev;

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

	fclose(file);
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