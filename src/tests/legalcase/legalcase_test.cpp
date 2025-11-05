//#define ENABLE_LEGALCASE_TEST  // Uncomment this line to enable the Legalcase tests

#include "gtest/gtest.h"
#include "../../legalcase/header/legalcase.h"  // Adjust this include path based on your project structure

#define UNIT_TESTING
#define MAX_YEARS 10
#define MAX_MONTHS 12
#define MAX_DAYS 31

extern DeletedCasesStack deletedCasesStack;
extern int hashTableProbing[TABLE_SIZE];
extern HashTableEntry* hashTable[TABLE_SIZE];
extern HuffmanCode huffmanCodes[256];

class LegalCaseTrackerTest : public ::testing::Test {
protected:
    const char* inputTest = "inputTest.txt";
    const char* outputTest = "outputTest.txt";
    const char* testCaseFile = "test_case.bin";

    void SetUp() override {
        // Set up test data.
        initializeHashTable();
        createTestCaseFile();
        insertTestCasesIntoHashTable();
    }

    void TearDown() override {
        remove(inputTest);
        remove(outputTest);
        remove(testCaseFile);
    }

    void simulateUserInput(const char* userInput) {
        FILE* fileinput = fopen(inputTest, "wb");
        fputs(userInput, fileinput);
        fclose(fileinput);
        freopen(inputTest, "rb", stdin);
        freopen(outputTest, "wb", stdout);
    }

    void resetStdinStdout() {
        fclose(stdin);
        fflush(stdout);
#ifdef _WIN32
        freopen("CON", "a", stdout);
        freopen("CON", "r", stdin);
#else
        freopen("/dev/tty", "a", stdout);
        freopen("/dev/tty", "r", stdin);
#endif // _WIN32
    }

    void createTestCaseFile() {
        LegalCase cases[] = {
            {1, "Case1", "Plaintiff1", "Defendant1", "Type1", "01/01/2023", "05/05/2023"},
            {2, "Case2", "Plaintiff2", "Defendant2", "Type2", "02/01/2023", "06/06/2023"},
            {3, "Case3", "Plaintiff3", "Defendant3", "Type3", "03/01/2023", "07/07/2023"},
            {4, "Case4", "Plaintiff4", "Defendant4", "Type4", "04/01/2023", "08/08/2023"},
            {5, "Case5", "Plaintiff5", "Defendant5", "Type5", "05/01/2023", "09/09/2023"}
        };

        FILE* file = fopen(testCaseFile, "wb");
        if (file) {
            fwrite(cases, sizeof(LegalCase), 5, file);
            fclose(file);
        }
    }

    void insertTestCasesIntoHashTable() {
        LegalCase cases[] = {
            {1, "Case1", "Plaintiff1", "Defendant1", "Type1", "01/01/2023", "05/05/2023"},
            {2, "Case2", "Plaintiff2", "Defendant2", "Type2", "02/01/2023", "06/06/2023"},
            {3, "Case3", "Plaintiff3", "Defendant3", "Type3", "03/01/2023", "07/07/2023"},
            {4, "Case4", "Plaintiff4", "Defendant4", "Type4", "04/01/2023", "08/08/2023"},
            {5, "Case5", "Plaintiff5", "Defendant5", "Type5", "05/01/2023", "09/09/2023"}
        };

        for (const auto& legalCase : cases) {
            insertIntoHashTable(legalCase);
        }
    }
};
TEST_F(LegalCaseTrackerTest, MainMenuTest) {
    // Simulated valid input (e.g., 5)
    simulateUserInput("4\n");

    // Call getInput function
    bool result = mainMenu();

    // Reset standard input and output
    resetStdinStdout();

    // Check if input was received correctly
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, MainMenuTest2) {
    // Simulated valid input (e.g., 5)
    simulateUserInput("4\n1\n\10\n4\n3\n");

    // Call getInput function
    bool result = mainMenu();

    // Reset standard input and output
    resetStdinStdout();

    // Check if input was received correctly
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, MainMenuTest1) {
    // Simulated user input: enter createDocument function with "2", then enter example ID and other information
    simulateUserInput("3\n4\n4\n\3\n");

    // Call mainMenu function and test result
    bool result = mainMenu();

    // Reset standard input and output
    resetStdinStdout();

    // Check if function executed successfully
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, MainMenuTest4) {
    // Simulated user input: enter createDocument function with "2", then enter example ID and other information
    simulateUserInput("1\n10\n4\n\3\n");

    // Call mainMenu function and test result
    bool result = mainMenu();

    // Reset standard input and output
    resetStdinStdout();

    // Check if function executed successfully
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, MainMenu_InvalidInput) {
    simulateUserInput("12313\n\n4\n");

    bool result = mainMenu();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, CaseTracking_InvalidInput) {
    simulateUserInput("12313\n\n10\n");

    bool result = caseTracking();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, ValidInputTest) {
    // Simulated valid input (e.g., 5)
    simulateUserInput("5\n");

    // Call getInput function
    int result = getInput();

    // Reset standard input and output
    resetStdinStdout();

    // Check if input was received correctly
    EXPECT_EQ(result, 5);
}

TEST_F(LegalCaseTrackerTest, InvalidInputTest) {
    // Simulated invalid input (e.g., 'abc' followed by valid '3')
    simulateUserInput("abc\n3\n");

    // Call getInput function
    int result = getInput();

    // Reset standard input and output
    resetStdinStdout();

    // Check if it correctly retries until valid input is received
    EXPECT_EQ(result, 3);
}

void checkValidDate(int day, int month, int year, bool expected) {
    bool result = isValidDate(day, month, year);
    EXPECT_EQ(result, expected);
}

TEST_F(LegalCaseTrackerTest, ValidDates) {
    // Valid date tests
    checkValidDate(15, 5, 2023, true);
    checkValidDate(29, 2, 2024, true);
    checkValidDate(31, 1, 2023, true);
    checkValidDate(30, 4, 2023, true);
}

TEST_F(LegalCaseTrackerTest, InitializeSparseMatrixTest) {
    // Verify all elements of sparse matrix are zero
    initializeSparseMatrix(); // Calling the function here to ensure it actually runs
    for (int year = 0; year < MAX_YEARS; year++) {
        for (int month = 0; month < MAX_MONTHS; month++) {
            for (int day = 0; day < MAX_DAYS; day++) {
                EXPECT_EQ(sparseMatrix[year][month][day], 0);
            }
        }
    }
}
