/**
 * @file legalcase.h
 *
 * @brief Provides functions for math. utilities
 */

#ifndef LEGALCASE_H
#define LEGALCASE_H

#include "../../utility/header/commonTypes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CASES 100
#define FILE_NAME "cases.bin"
#define TABLE_SIZE 100
#define MAX_YEARS 10  // For example, sparse matrix will cover 10 years
#define STACK_SIZE 100
#define MAX_MONTHS 12
#define MAX_DAYS 31
#define MAX 44  // B+ Tree düğümdeki maksimum anahtar sayısı
#define MAX_CODE_LENGTH 100 //huffman
#define MAX_ATTEMPTS 1000



typedef struct LegalCase {
    int caseID;
    char caseTitle[100];
    char caseType[50];
    char date[11];
    char defendant[50];
    char plaintiff[50];
    char scheduled[45];
} LegalCase;

// Çift yönlü bagli liste düðümü
typedef struct CaseNode {
    LegalCase data;
    struct CaseNode* next;
    struct CaseNode* prev;
} CaseNode;



// XOR bağlantısı için özel PlaintiffNode yapısı
typedef struct PlaintiffNode {
    LegalCase data;
    struct PlaintiffNode* both;  // XOR gösterici bağlantısı
} PlaintiffNode;

// Silinen davalar için stack yapısı
typedef struct {
    LegalCase cases[STACK_SIZE];
    int top;
} DeletedCasesStack;


// HashTableEntry yapısı
typedef struct HashTableEntry {
    int caseID;
    LegalCase caseData;
    struct HashTableEntry* next; // Zincirleme için
} HashTableEntry;

// B+ Tree düğümü
typedef struct BPlusTreeNode {
    int keys[MAX];
    LegalCase* cases[MAX];
    struct BPlusTreeNode* children[MAX + 1];
    bool isLeaf;
    int numKeys;
    struct BPlusTreeNode* next;  // Yaprak düğümler arasındaki bağlantı
} BPlusTreeNode;

// B+ Tree yapısı
typedef struct {
    BPlusTreeNode* root;
} BPlusTree;

// SCC algotihm
typedef struct {
    int id;
    char name[40];
} CaseTypeForSCC;

// Hash table'ı burada extern ile bildiriyoruz
extern HashTableEntry* hashTable[TABLE_SIZE];

// Hash table fonksiyonlarını bildiriyoruz
unsigned int hash(int caseID);
void insertIntoHashTable(LegalCase newCase);
LegalCase* searchInHashTable(int caseID);
void deleteFromHashTable(int caseID);



// Şifreyi Huffman kodlarına dönüştürüp kaydetmek için yapı
typedef struct {
    char character;
    char code[MAX_CODE_LENGTH];
} HuffmanCode;


extern HuffmanCode huffmanCodes[256]; // Huffman kodlarını sakla

#define MAX_TREE_HT 100

// Huffman tree node
struct MinHeapNode {
    char data;
    unsigned freq;
    struct MinHeapNode* left, * right;
};

// MinHeap: Min Heap (küçük heap)
struct MinHeap {
    unsigned size;
    unsigned capacity;
    struct MinHeapNode** array;
};

// Her dava türü için bir numaralandırma (enum)
typedef enum {
    Criminal, Civil, Commercial, Administrative,
    Divorce, Custody, Traffic, Dismissal,
    Compensation, Inheritance, TitleDeed,
    NUM_CASE_TYPES
} CaseType;



void clearScreen();

int getInput();

bool isValidDate(int day, int month, int year);

void initializeSparseMatrix();

void findNextAvailableDate(int* day, int* month, int* year);

bool mainMenu();

bool caseTracking();

void initializeHashTable();

int hashFunction(int caseID);

bool quadraticProbing(int caseID);

bool progressiveOverflow(int caseID);

bool linearProbing(int caseID);

int secondHashFunction(int caseID);

bool doubleHashing(int caseID);

bool isHashTableFull();

void printHashTable();

bool addCase();

void pushDeletedCase(LegalCase deletedCase);

bool deleteCase();

bool undoDeleteCase();

LegalCase popDeletedCase();

bool incorrectDeletionCase();

bool appendNode(CaseNode** head, LegalCase data);

bool isDeleted(int caseID);

bool printCase(CaseNode* node);

bool currentCases();

int compareDates(const char* date1, const char* date2);

int heapify(LegalCase arr[], int n, int i);

void heapSort(LegalCase arr[], int n);

bool caseDates();

void insertInNode(BPlusTreeNode* node, int key, LegalCase* newCase);

void insert(BPlusTree* tree, int key, LegalCase* newCase);

bool printSortedCases(BPlusTreeNode* node);

bool sortByID();

// Forward declarations for graph structures
struct Node;
struct Graph;
struct Queue;

struct Node* createNode(CaseType caseType);
struct Graph* createGraph(int vertices);
void addEdge(struct Graph* graph, CaseType src, CaseType dest);

bool displayPlaintiffs();

int computeLPSArray(const char* pattern, int M, int* lps);

bool KMPSearch(const char* pattern, const char* text);

void BFS(struct Graph* graph, CaseType startCaseType);

void DFS(struct Graph* graph, CaseType startCaseType);

struct Queue* createQueue();

int isEmpty(struct Queue* q);

void enqueue(struct Queue* q, int value);

int dequeue(struct Queue* q);

bool casesThatMayBeConnectedMenu();

void addEdge(int u, int v);

void SCC(int u);

bool casesThatMayAriseMenu();






bool createDocument();

bool documents();

bool allDocuments();

int computeLPSArray(const char* pattern, int M, int* lps);

bool KMPSearch(const char* pattern, const char* text);

bool searchingWithCaseTitle();

void insertIntoHashTable(LegalCase newCase);

void deleteFromHashTable(int caseID);

bool searchByID();

void swapMinHeapNode(struct MinHeapNode** a, struct MinHeapNode** b);

void minHeapify(struct MinHeap* minHeap, int idx);

int isSizeOne(struct MinHeap* minHeap);

void insertMinHeap(struct MinHeap* minHeap, struct MinHeapNode* minHeapNode);

void printCodes(struct MinHeapNode* root, int arr[], int top);

void HuffmanCodes(char data[], int freq[], int size);

void generateHuffmanCodes(char* str, int size);

void encodePassword(const char* password, char* encodedPassword);

bool registerUser();

bool loginUser();

bool mainEntry();

int readOutput(const char* outputFilePath, char* buffer, size_t bufferSize);

void addPlaintiffNode(PlaintiffNode** head, LegalCase data);

void printPlaintiff(PlaintiffNode* node);

bool displayPlaintiffs();

extern int sparseMatrix[MAX_YEARS][MAX_MONTHS][MAX_DAYS];


struct MinHeap* createMinHeap(unsigned capacity);

struct MinHeapNode* extractMin(struct MinHeap* minHeap);

struct MinHeapNode* newNode(char data, unsigned freq);



#endif // LEGALCASE_H