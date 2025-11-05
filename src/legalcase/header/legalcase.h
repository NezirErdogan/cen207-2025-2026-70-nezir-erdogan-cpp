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
#endif // LEGALCASE_H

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
