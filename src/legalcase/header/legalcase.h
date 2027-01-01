/**
 * @file legalcase.h
 *
 * @brief Legal Case Tracker header file providing data structures and functions for managing legal cases.
 */

#ifndef LEGALCASE_H
#define LEGALCASE_H

#include "../../utility/header/commonTypes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CASES 100        /**< Maximum number of cases that can be stored */
#define FILE_NAME "cases.bin" /**< Binary file name for storing case data */
#define TABLE_SIZE 100        /**< Size of the hash table */
#define MAX_YEARS 10          /**< Maximum years covered by sparse matrix (e.g., 10 years) */
#define STACK_SIZE 100        /**< Maximum size of the deleted cases stack */
#define MAX_MONTHS 12         /**< Maximum number of months in a year */
#define MAX_DAYS 31           /**< Maximum number of days in a month */
#define MAX 44                /**< Maximum number of keys in a B+ Tree node */
#define MAX_CODE_LENGTH 100   /**< Maximum length for Huffman code strings */
#define MAX_ENCODED_LENGTH 1024 /**< Maximum length of an encoded password */
#define MAX_ATTEMPTS 1000     /**< Maximum number of attempts for hash table operations */

/**
 * @brief Structure representing a legal case.
 */
typedef struct LegalCase {
    int caseID;              /**< Unique identifier for the case */
    char caseTitle[100];     /**< Title of the legal case */
    char caseType[50];      /**< Type of the case (e.g., Criminal, Civil) */
    char date[11];          /**< Date when the case was opened (format: DD/MM/YYYY) */
    char defendant[50];     /**< Name of the defendant */
    char plaintiff[50];     /**< Name of the plaintiff */
    char scheduled[45];     /**< Scheduled hearing date (format: DD/MM/YYYY) */
} LegalCase;

/**
 * @brief Node structure for double-linked list of cases.
 */
typedef struct CaseNode {
    LegalCase data;         /**< Legal case data stored in the node */
    struct CaseNode* next;  /**< Pointer to the next node */
    struct CaseNode* prev;  /**< Pointer to the previous node */
} CaseNode;

/**
 * @brief Node structure for XOR-linked list of plaintiffs.
 */
typedef struct PlaintiffNode {
    LegalCase data;              /**< Legal case data associated with the plaintiff */
    struct PlaintiffNode* both;  /**< XOR pointer linking to both previous and next nodes */
} PlaintiffNode;

/**
 * @brief Stack structure for storing deleted cases (LIFO).
 */
typedef struct {
    LegalCase cases[STACK_SIZE]; /**< Array of deleted cases */
    int top;                     /**< Index of the top element in the stack */
} DeletedCasesStack;

/**
 * @brief Hash table entry structure using chaining for collision resolution.
 */
typedef struct HashTableEntry {
    int caseID;                      /**< Case ID used as key */
    LegalCase caseData;              /**< Legal case data */
    struct HashTableEntry* next;      /**< Pointer to next entry in the chain */
} HashTableEntry;

/**
 * @brief B+ Tree node structure for efficient case sorting and searching.
 */
typedef struct BPlusTreeNode {
    int keys[MAX];                           /**< Array of keys stored in the node */
    LegalCase* cases[MAX];                   /**< Array of pointers to case data */
    struct BPlusTreeNode* children[MAX + 1]; /**< Array of child node pointers */
    bool isLeaf;                             /**< Flag indicating if node is a leaf */
    int numKeys;                             /**< Number of keys currently in the node */
    struct BPlusTreeNode* next;               /**< Pointer to next leaf node for sequential access */
} BPlusTreeNode;

/**
 * @brief B+ Tree structure for organizing cases by ID.
 */
typedef struct {
    BPlusTreeNode* root; /**< Root node of the B+ Tree */
} BPlusTree;

/**
 * @brief Structure for case type information used in SCC (Strongly Connected Components) algorithm.
 */
typedef struct {
    int id;        /**< Unique identifier for the case type */
    char name[40]; /**< Name of the case type */
} CaseTypeForSCC;

/** @brief Hash table array for storing case entries using chaining. */
extern HashTableEntry* hashTable[TABLE_SIZE];

/**
 * @brief Calculates hash value for a given case ID.
 *
 * @param caseID  The case ID to hash.
 * @return        Hash value (index in hash table).
 */
unsigned int hash(int caseID);

/**
 * @brief Inserts a new case into the hash table.
 *
 * @param newCase  The legal case to insert.
 */
void insertIntoHashTable(LegalCase newCase);

/**
 * @brief Searches for a case in the hash table by ID.
 *
 * @param caseID  The case ID to search for.
 * @return        Pointer to the found case, or NULL if not found.
 */
LegalCase* searchInHashTable(int caseID);

/**
 * @brief Deletes a case from the hash table by ID.
 *
 * @param caseID  The case ID to delete.
 */
void deleteFromHashTable(int caseID);

/**
 * @brief Structure for storing Huffman encoding information.
 */
typedef struct {
    char character;              /**< Character being encoded */
    char code[MAX_CODE_LENGTH];  /**< Huffman code for the character */
} HuffmanCode;

/** @brief Global array storing Huffman codes for all possible characters. */
extern HuffmanCode huffmanCodes[256];

#define MAX_TREE_HT 100 /**< Maximum height of Huffman tree */

/**
 * @brief Node structure for Huffman tree (min heap node).
 */
struct MinHeapNode {
    char data;                          /**< Character stored in the node */
    unsigned freq;                     /**< Frequency of the character */
    struct MinHeapNode* left;           /**< Left child pointer */
    struct MinHeapNode* right;          /**< Right child pointer */
};

/**
 * @brief Min heap structure for Huffman tree construction.
 */
struct MinHeap {
    unsigned size;                    /**< Current number of elements in heap */
    unsigned capacity;                /**< Maximum capacity of the heap */
    struct MinHeapNode** array;       /**< Array of pointers to heap nodes */
};

/**
 * @brief Enumeration of legal case types.
 */
typedef enum {
    Criminal,      /**< Criminal case */
    Civil,         /**< Civil case */
    Commercial,    /**< Commercial case */
    Administrative,/**< Administrative case */
    Divorce,       /**< Divorce case */
    Custody,       /**< Custody case */
    Traffic,       /**< Traffic violation case */
    Dismissal,     /**< Dismissal case */
    Compensation,  /**< Compensation case */
    Inheritance,   /**< Inheritance case */
    TitleDeed,     /**< Title deed case */
    NUM_CASE_TYPES /**< Total number of case types */
} CaseType;



/**
 * @brief Clears the console screen.
 */
void clearScreen();

/**
 * @brief Gets integer input from the user with validation.
 *
 * @return  The integer value entered by the user.
 */
int getInput();

/**
 * @brief Validates if a given date is valid.
 *
 * @param day    Day of the month (1-31).
 * @param month  Month of the year (1-12).
 * @param year   Year value.
 * @return       True if the date is valid, false otherwise.
 */
bool isValidDate(int day, int month, int year);

/**
 * @brief Initializes the sparse matrix for date scheduling to zero.
 */
void initializeSparseMatrix();

/**
 * @brief Finds the next available date in the sparse matrix.
 *
 * @param day    Pointer to store the found day.
 * @param month  Pointer to store the found month.
 * @param year   Pointer to store the found year.
 */
void findNextAvailableDate(int* day, int* month, int* year);

/**
 * @brief Displays and handles the main menu of the application.
 *
 * @return  True when user chooses to exit.
 */
bool mainMenu();

/**
 * @brief Displays and handles the case tracking menu.
 *
 * @return  True when user chooses to exit.
 */
bool caseTracking();

/**
 * @brief Initializes the hash table by setting all entries to NULL.
 */
void initializeHashTable();

/**
 * @brief Hash function to calculate index for a case ID.
 *
 * @param caseID  The case ID to hash.
 * @return        Hash index in the range [0, TABLE_SIZE-1].
 */
int hashFunction(int caseID);

/**
 * @brief Inserts a case ID into hash table using quadratic probing.
 *
 * @param caseID  The case ID to insert.
 * @return        True if insertion successful, false otherwise.
 */
bool quadraticProbing(int caseID);

/**
 * @brief Inserts a case ID into hash table using progressive overflow.
 *
 * @param caseID  The case ID to insert.
 * @return        True if insertion successful, false otherwise.
 */
bool progressiveOverflow(int caseID);

/**
 * @brief Inserts a case ID into hash table using linear probing.
 *
 * @param caseID  The case ID to insert.
 * @return        True if insertion successful, false otherwise.
 */
bool linearProbing(int caseID);

/**
 * @brief Second hash function for double hashing collision resolution.
 *
 * @param caseID  The case ID to hash.
 * @return        Second hash value.
 */
int secondHashFunction(int caseID);

/**
 * @brief Inserts a case ID into hash table using double hashing.
 *
 * @param caseID  The case ID to insert.
 * @return        True if insertion successful, false otherwise.
 */
bool doubleHashing(int caseID);

/**
 * @brief Checks if the hash table is full.
 *
 * @return  True if hash table is full, false otherwise.
 */
bool isHashTableFull();

/**
 * @brief Prints all entries in the hash table.
 */
void printHashTable();

/**
 * @brief Adds a new legal case to the system.
 *
 * @return  True if case was added successfully, false otherwise.
 */
bool addCase();

/**
 * @brief Pushes a deleted case onto the stack.
 *
 * @param deletedCase  The case to push onto the stack.
 */
void pushDeletedCase(LegalCase deletedCase);

/**
 * @brief Deletes a case from the system.
 *
 * @return  True if case was deleted successfully, false otherwise.
 */
bool deleteCase();

/**
 * @brief Undoes the last case deletion by restoring it from the stack.
 *
 * @return  True if undo was successful, false otherwise.
 */
bool undoDeleteCase();

/**
 * @brief Pops a deleted case from the stack.
 *
 * @return  The legal case that was popped from the stack.
 */
LegalCase popDeletedCase();

/**
 * @brief Handles incorrect deletion by allowing user to restore deleted cases.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool incorrectDeletionCase();

/**
 * @brief Appends a new node to a double-linked list.
 *
 * @param head  Pointer to the head pointer of the list.
 * @param data  Legal case data to append.
 * @return      True if node was appended successfully, false otherwise.
 */
bool appendNode(CaseNode** head, LegalCase data);

/**
 * @brief Checks if a case ID has been deleted.
 *
 * @param caseID  The case ID to check.
 * @return        True if case is deleted, false otherwise.
 */
bool isDeleted(int caseID);

/**
 * @brief Prints information about a case node.
 *
 * @param node  Pointer to the case node to print.
 * @return      True if printing was successful, false otherwise.
 */
bool printCase(CaseNode* node);

/**
 * @brief Displays all current cases in the system.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool currentCases();

/**
 * @brief Compares two date strings.
 *
 * @param date1  First date string (format: DD/MM/YYYY).
 * @param date2  Second date string (format: DD/MM/YYYY).
 * @return       Positive value if date1 > date2, negative if date1 < date2, 0 if equal.
 */
int compareDates(const char* date1, const char* date2);

/**
 * @brief Maintains heap property for a max heap of legal cases.
 *
 * @param arr  Array of legal cases.
 * @param n    Size of the array.
 * @param i    Index of the root node to heapify.
 * @return     Non-zero value if heapify was performed, 0 otherwise.
 */
int heapify(LegalCase arr[], int n, int i);

/**
 * @brief Sorts an array of legal cases using heap sort algorithm.
 *
 * @param arr  Array of legal cases to sort.
 * @param n    Number of elements in the array.
 */
void heapSort(LegalCase arr[], int n);

/**
 * @brief Displays and manages case dates using sparse matrix.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool caseDates();

/**
 * @brief Inserts a key and case into a B+ Tree node.
 *
 * @param node     Pointer to the B+ Tree node.
 * @param key      Key value to insert.
 * @param newCase  Pointer to the legal case data.
 */
void insertInNode(BPlusTreeNode* node, int key, LegalCase* newCase);

/**
 * @brief Inserts a key and case into a B+ Tree.
 *
 * @param tree     Pointer to the B+ Tree structure.
 * @param key      Key value to insert.
 * @param newCase  Pointer to the legal case data.
 */
void insert(BPlusTree* tree, int key, LegalCase* newCase);

/**
 * @brief Prints all cases in sorted order from a B+ Tree.
 *
 * @param node  Pointer to the root node of the B+ Tree.
 * @return      True if printing was successful, false otherwise.
 */
bool printSortedCases(BPlusTreeNode* node);

/**
 * @brief Sorts cases by ID using B+ Tree and displays them.
 *
 * @return  True if sorting and display was successful, false otherwise.
 */
bool sortByID();

/**
 * @brief Forward declaration for graph node structure.
 * 
 * Represents a node in the adjacency list of a graph used for case type relationships.
 * Defined in the implementation file.
 */
struct Node;

/**
 * @brief Forward declaration for graph structure.
 * 
 * Represents a graph data structure used to model relationships between different case types.
 * Defined in the implementation file.
 */
struct Graph;

/**
 * @brief Forward declaration for queue structure.
 * 
 * Represents a queue data structure used for BFS traversal in the case type graph.
 * Defined in the implementation file.
 */
struct Queue;

/**
 * @brief Creates a new graph node for a given case type.
 *
 * @param caseType  The case type for the node.
 * @return          Pointer to the created node.
 */
struct Node* createNode(CaseType caseType);

/**
 * @brief Creates a new graph with specified number of vertices.
 *
 * @param vertices  Number of vertices in the graph.
 * @return         Pointer to the created graph.
 */
struct Graph* createGraph(int vertices);

/**
 * @brief Adds an edge between two case types in the graph.
 *
 * @param graph  Pointer to the graph structure.
 * @param src    Source case type.
 * @param dest   Destination case type.
 */
void addEdge(struct Graph* graph, CaseType src, CaseType dest);

/**
 * @brief Displays all plaintiffs using XOR-linked list navigation.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool displayPlaintiffs();

/**
 * @brief Computes the Longest Proper Prefix which is also Suffix (LPS) array for KMP algorithm.
 *
 * @param pattern  The pattern string to process.
 * @param M        Length of the pattern.
 * @param lps      Array to store the LPS values.
 * @return         Non-zero value on success, 1 if pattern is empty or lps is NULL.
 */
int computeLPSArray(const char* pattern, int M, int* lps);

/**
 * @brief Searches for a pattern in text using Knuth-Morris-Pratt (KMP) algorithm.
 *
 * @param pattern  The pattern string to search for.
 * @param text     The text string to search in.
 * @return         True if pattern is found, false otherwise.
 */
bool KMPSearch(const char* pattern, const char* text);

/**
 * @brief Performs Breadth-First Search (BFS) on the case type graph.
 *
 * @param graph         Pointer to the graph structure.
 * @param startCaseType Starting case type for BFS traversal.
 */
void BFS(struct Graph* graph, CaseType startCaseType);

/**
 * @brief Performs Depth-First Search (DFS) on the case type graph.
 *
 * @param graph         Pointer to the graph structure.
 * @param startCaseType Starting case type for DFS traversal.
 */
void DFS(struct Graph* graph, CaseType startCaseType);

/**
 * @brief Creates a new queue structure.
 *
 * @return  Pointer to the created queue.
 */
struct Queue* createQueue();

/**
 * @brief Checks if a queue is empty.
 *
 * @param q  Pointer to the queue.
 * @return   Non-zero if queue is empty, 0 otherwise.
 */
int isEmpty(struct Queue* q);

/**
 * @brief Adds an element to the rear of the queue.
 *
 * @param q      Pointer to the queue.
 * @param value  Value to enqueue.
 */
void enqueue(struct Queue* q, int value);

/**
 * @brief Removes and returns an element from the front of the queue.
 *
 * @param q  Pointer to the queue.
 * @return   The dequeued value.
 */
int dequeue(struct Queue* q);

/**
 * @brief Displays menu for finding cases that may be connected.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool casesThatMayBeConnectedMenu();

/**
 * @brief Adds an edge between two vertices in the graph (for SCC algorithm).
 *
 * @param u  Source vertex.
 * @param v  Destination vertex.
 */
void addEdge(int u, int v);

/**
 * @brief Performs Strongly Connected Components (SCC) algorithm using DFS.
 *
 * @param u  Starting vertex for SCC computation.
 */
void SCC(int u);

/**
 * @brief Displays menu for finding cases that may arise based on current case type.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool casesThatMayAriseMenu();






/**
 * @brief Creates a new legal document for a case.
 *
 * @return  True if document was created successfully, false otherwise.
 */
bool createDocument();

/**
 * @brief Displays menu for document operations.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool documents();

/**
 * @brief Displays all documents in the system.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool allDocuments();

/**
 * @brief Searches for cases by title using KMP pattern matching.
 *
 * @return  True if search completed successfully, false otherwise.
 */
bool searchingWithCaseTitle();

/**
 * @brief Searches for a case by ID in the hash table and file.
 *
 * @return  True if search completed successfully, false otherwise.
 */
bool searchByID();

/**
 * @brief Swaps two min heap nodes.
 *
 * @param a  Pointer to pointer of first node.
 * @param b  Pointer to pointer of second node.
 */
void swapMinHeapNode(struct MinHeapNode** a, struct MinHeapNode** b);

/**
 * @brief Maintains min heap property for Huffman tree construction.
 *
 * @param minHeap  Pointer to the min heap structure.
 * @param idx      Index of the node to heapify.
 */
void minHeapify(struct MinHeap* minHeap, int idx);

/**
 * @brief Checks if min heap has only one element.
 *
 * @param minHeap  Pointer to the min heap structure.
 * @return         Non-zero if heap has one element, 0 otherwise.
 */
int isSizeOne(struct MinHeap* minHeap);

/**
 * @brief Inserts a node into the min heap.
 *
 * @param minHeap      Pointer to the min heap structure.
 * @param minHeapNode  Pointer to the node to insert.
 */
void insertMinHeap(struct MinHeap* minHeap, struct MinHeapNode* minHeapNode);

/**
 * @brief Prints Huffman codes by traversing the tree.
 *
 * @param root  Pointer to the root of the Huffman tree.
 * @param arr   Array to store the code during traversal.
 * @param top   Current position in the code array.
 */
void printCodes(struct MinHeapNode* root, int arr[], int top);

/**
 * @brief Generates Huffman codes for given character data and frequencies.
 *
 * @param data   Array of characters.
 * @param freq   Array of frequencies corresponding to characters.
 * @param size   Number of characters in the arrays.
 */
void HuffmanCodes(char data[], int freq[], int size);

/**
 * @brief Generates Huffman codes for a given string.
 *
 * @param str   Input string to encode.
 * @param size  Length of the string.
 */
void generateHuffmanCodes(char* str, int size);

/**
 * @brief Encodes a password using Huffman codes.
 *
 * @param password        Input password to encode.
 * @param encodedPassword Output buffer to store encoded password.
 */
void encodePassword(const char* password, char* encodedPassword);

/**
 * @brief Registers a new user with password encoding.
 *
 * @return  True if registration was successful, false otherwise.
 */
bool registerUser();

/**
 * @brief Authenticates a user by checking username and password.
 *
 * @return  True if login was successful, false otherwise.
 */
bool loginUser();

/**
 * @brief Main entry point for user authentication and menu navigation.
 *
 * @return  True if operation completed successfully, false otherwise.
 */
bool mainEntry();

/**
 * @brief Reads output from a file into a buffer.
 *
 * @param outputFilePath  Path to the output file.
 * @param buffer          Buffer to store the file contents.
 * @param bufferSize      Size of the buffer.
 * @return                Number of bytes read, or -1 on error.
 */
int readOutput(const char* outputFilePath, char* buffer, size_t bufferSize);

/**
 * @brief Adds a plaintiff node to an XOR-linked list.
 *
 * @param head  Pointer to the head pointer of the XOR-linked list.
 * @param data  Legal case data to add.
 */
void addPlaintiffNode(PlaintiffNode** head, LegalCase data);

/**
 * @brief Prints information about a plaintiff node.
 *
 * @param node  Pointer to the plaintiff node to print.
 */
void printPlaintiff(PlaintiffNode* node);

/** @brief Sparse matrix for tracking scheduled dates [year][month][day]. */
extern int sparseMatrix[MAX_YEARS][MAX_MONTHS][MAX_DAYS];

/**
 * @brief Creates a new min heap with specified capacity.
 *
 * @param capacity  Maximum number of elements the heap can hold.
 * @return          Pointer to the created min heap.
 */
struct MinHeap* createMinHeap(unsigned capacity);

/**
 * @brief Extracts the minimum element from the min heap.
 *
 * @param minHeap  Pointer to the min heap structure.
 * @return         Pointer to the extracted minimum node.
 */
struct MinHeapNode* extractMin(struct MinHeap* minHeap);

/**
 * @brief Creates a new min heap node with given data and frequency.
 *
 * @param data  Character data for the node.
 * @param freq  Frequency of the character.
 * @return      Pointer to the created node.
 */
struct MinHeapNode* newNode(char data, unsigned freq);



#endif // LEGALCASE_H