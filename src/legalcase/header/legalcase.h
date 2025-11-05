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