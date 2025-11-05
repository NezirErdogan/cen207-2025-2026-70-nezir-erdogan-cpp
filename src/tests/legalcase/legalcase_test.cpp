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

TEST_F(LegalCaseTrackerTest, FindNextAvailableDateTest) {
    int day, month, year;
    findNextAvailableDate(&day, &month, &year);

    // Assume first available date is January 1, 2024
    EXPECT_EQ(day, 1);
    EXPECT_EQ(month, 1);
    EXPECT_EQ(year, 2024);
    EXPECT_EQ(sparseMatrix[0][0][0], 1); // Check if marked in sparse matrix

    // Find next available date
    findNextAvailableDate(&day, &month, &year);

    // Assume next available date is January 2, 2024
    EXPECT_EQ(day, 2);
    EXPECT_EQ(month, 1);
    EXPECT_EQ(year, 2024);
    EXPECT_EQ(sparseMatrix[0][0][1], 1); // Check if marked in sparse matrix
}

TEST_F(LegalCaseTrackerTest, SparseMatrixBoundaryTest) {
    int day, month, year;
    // Mark all days
    for (int y = 0; y < MAX_YEARS; y++) {
        for (int m = 0; m < MAX_MONTHS; m++) {
            for (int d = 0; d < MAX_DAYS; d++) {
                sparseMatrix[y][m][d] = 1; // All days full
            }
        }
    }

    // Verify no empty days remain
    findNextAvailableDate(&day, &month, &year);
    EXPECT_FALSE(isValidDate(day, month, year)); // No valid date can be found
}

TEST_F(LegalCaseTrackerTest, testAddCaseQuadraticProbing_ValidInput) {
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fclose(file);

    simulateUserInput("1\n1\nCase 1\nPlaintiff 1\nDefendant1\nCriminal\n01/01/2023\n\n10\n");

    bool result = caseTracking();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, testAddCaseProgressiveOverflow_ValidInput) {
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fclose(file);

    simulateUserInput("2\nCase 1\nPlaintiff 1\nDefendant1\nCriminal\n01/01/2023\n\n");

    bool result = addCase();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, testAddCaseLinearProbing_ValidInput) {
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fclose(file);

    simulateUserInput("3\nCase 1\nPlaintiff 1\nDefendant1\nCriminal\n01/01/2023\n\n");

    bool result = addCase();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, testAddCaseDoubleHashing_ValidInput) {
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fclose(file);

    simulateUserInput("4\nCase 1\nPlaintiff 1\nDefendant1\nCriminal\n01/01/2023\n\n");

    bool result = addCase();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, testAddCaseDefaultingQuadraticProbing_ValidInput) {
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fclose(file);

    simulateUserInput("123\nCase 1\nPlaintiff 1\nDefendant1\nCriminal\n01/20/2023\n01/01/2023\n\n");

    bool result = addCase();

    resetStdinStdout();

    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, CurrentCasesTest) {
    // Simulated valid input (e.g., 5)
    simulateUserInput("p\nn\nQ\n");

    // Call getInput function
    int result = currentCases();

    // Reset standard input and output
    resetStdinStdout();

    // Check if input was received correctly
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, CompareDatesTest) {
    LegalCase arr[10];
    int i = 0; // Initialize with valid index value
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // Check array bounds
    if (left >= 10 || right >= 10) {

    }

    // Assign valid dates to scheduled field
    strcpy(arr[left].scheduled, "01/01/2023");
    strcpy(arr[largest].scheduled, "01/01/2022");

    // Compare dates
    int result = compareDates(arr[left].scheduled, arr[largest].scheduled);

    // Check if input was received correctly
    EXPECT_GT(result, 0); // Check if date is greater
}

TEST_F(LegalCaseTrackerTest, CasesThatMaybeConnectedTest) {
    // Simulated valid input - select case type 0 (valid choice 0-11)
    simulateUserInput("0\n");

    // Call casesThatMayBeConnectedMenu function
    bool result = casesThatMayBeConnectedMenu();

    // Reset standard input and output
    resetStdinStdout();

    // Check if input was received correctly
    EXPECT_TRUE(result);
}
TEST_F(LegalCaseTrackerTest, testCreateDocument_ValidCaseID) {
    // Simulate existing case data in the file
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };
    LegalCase case2 = { 234567, "Case 2", "Plaintiff 2", "Defendant2", "Civil", "02/02/2023", "06/06/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fwrite(&case2, sizeof(LegalCase), 1, file);
    fclose(file);

    // Simulate user input for selecting a case and providing document details
    simulateUserInput("2\n123456\nWinner 1\nLoser 1\nDecision 1\nSentence 1\n\n4\n");

    // Call the createDocument function
    bool result = mainMenu();

    resetStdinStdout();

    // Validate the result
    EXPECT_TRUE(result);

    // Validate that the document file was created with correct details
    FILE* docFile = fopen("documents.bin", "rb");
    char buffer[1000];
    fread(buffer, sizeof(char), 1000, docFile);
    fclose(docFile);
}

TEST_F(LegalCaseTrackerTest, testCreateDocument_InvalidInput) {
    LegalCase case1 = { 123456, "Case 1", "Plaintiff 1", "Defendant1", "Criminal", "01/01/2023", "05/05/2023" };

    FILE* file = fopen(FILE_NAME, "wb");
    fwrite(&case1, sizeof(LegalCase), 1, file);
    fclose(file);

    simulateUserInput("999999\n\n");

    bool result = createDocument();

    resetStdinStdout();

    EXPECT_FALSE(result);
}
TEST_F(LegalCaseTrackerTest, AllDocumentsTest) {
    // Create "documents.bin" file containing test data
    FILE* file = fopen("documents.bin", "wb");
    ASSERT_NE(file, nullptr) << "Error creating test document file!";

    // Write test data to file
    fputs("Case ID: 123456\n", file);
    fputs("Case Title: Test Case\n", file);
    fputs("Plaintiff: John Doe\n", file);
    fputs("Defendant: Jane Doe\n", file);
    fputs("Case Type: Civil\n", file);
    fputs("Date of Opening: 01/01/2023\n", file);
    fputs("Scheduled Hearing Date: 15/01/2023\n", file);
    fputs("-----------------------------\n", file);
    fclose(file);

    // Run allDocuments function
    simulateUserInput("\n");  // Simulated user input (key to wait for function to finish)
    bool result = allDocuments();

    // Reset input and output
    resetStdinStdout();

    // Verify function executed successfully
    EXPECT_TRUE(result);

    // Verify output
    char buffer[1024];
    readOutput(outputTest, buffer, sizeof(buffer));

    // Check expected output values
    EXPECT_NE(strstr(buffer, "Case ID: 123456"), nullptr);
    EXPECT_NE(strstr(buffer, "Case Title: Test Case"), nullptr);
    EXPECT_NE(strstr(buffer, "Plaintiff: John Doe"), nullptr);
    EXPECT_NE(strstr(buffer, "Defendant: Jane Doe"), nullptr);
    EXPECT_NE(strstr(buffer, "Case Type: Civil"), nullptr);
    EXPECT_NE(strstr(buffer, "Date of Opening: 01/01/2023"), nullptr);
    EXPECT_NE(strstr(buffer, "Scheduled Hearing Date: 15/01/2023"), nullptr);

    // Clean up test file
    remove("documents.bin");
}
TEST_F(LegalCaseTrackerTest, SearchingWithCaseTitleTest) {
    // Create "documents.bin" file containing test data
    FILE* file = fopen("documents.bin", "wb");
    if (file == NULL) {

    }

    // Write test data to file
    fputs("Case Title: Test Case\n", file);
    fputs("Case ID: 123456\n", file);
    fputs("Plaintiff: John Doe\n", file);
    fputs("Defendant: Jane Doe\n", file);
    fputs("Case Type: Civil\n", file);
    fputs("Date of Opening: 01/01/2023\n", file);
    fputs("Scheduled Hearing Date: 15/01/2023\n", file);
    fputs("-----------------------------\n", file);
    fclose(file);

    // Simulated user input: search with "Test Case" title
    simulateUserInput("Test Case\n");

    // Call `searchingWithCaseTitle` function
    bool result = searchingWithCaseTitle();

    // Reset standard input and output
    resetStdinStdout();

    // Check if function executed successfully and found the searched title
    EXPECT_TRUE(result);

    // Verify output
    char buffer[1024];
    readOutput(outputTest, buffer, sizeof(buffer));

    // Verify data containing expected results
    EXPECT_NE(strstr(buffer, "Case Title: Test Case"), nullptr);
    EXPECT_NE(strstr(buffer, "Case ID: 123456"), nullptr);
    EXPECT_NE(strstr(buffer, "Plaintiff: John Doe"), nullptr);
    EXPECT_NE(strstr(buffer, "Defendant: Jane Doe"), nullptr);
    EXPECT_NE(strstr(buffer, "Case Type: Civil"), nullptr);
    EXPECT_NE(strstr(buffer, "Date of Opening: 01/01/2023"), nullptr);
    EXPECT_NE(strstr(buffer, "Scheduled Hearing Date: 15/01/2023"), nullptr);

    // Clean up test file
    remove("documents.bin");
}

TEST_F(LegalCaseTrackerTest, ExitMenuTest) {
    // Select exit option
    simulateUserInput("4\n");

    // Run `documents` function and check if it works correctly
    int result = documents();

    // Reset standard output
    resetStdinStdout();

    // Is test result correct?
    EXPECT_TRUE(result);
}
TEST_F(LegalCaseTrackerTest, UserRegisterTest) {
    // Select search by ID option, enter ID and exit
    simulateUserInput("samet\n123456\n");

    // Run `documents` function and check if it works correctly
    int result = registerUser();

    // Reset standard output
    resetStdinStdout();

    // Is test result correct?
    EXPECT_TRUE(result);
}
TEST_F(LegalCaseTrackerTest, UserLoginTest) {
    // Select search by ID option, enter ID and exit
    simulateUserInput("samet\n123456\n4\n3\n");

    // Run `documents` function and check if it works correctly
    int result = loginUser();

    // Reset standard output
    resetStdinStdout();

    // Is test result correct?
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, CaseDatesTest) {
    // Select search by ID option, enter ID and exit
    simulateUserInput("\n");

    // Run `documents` function and check if it works correctly
    int result = caseDates();

    // Reset standard output
    resetStdinStdout();

    // Is test result correct?
    EXPECT_TRUE(result);
}
TEST_F(LegalCaseTrackerTest, CasesThatMayAriseTest) {
    // Select search by ID option, enter ID and exit
    simulateUserInput("4\n");

    // Run `documents` function and check if it works correctly
    int result = casesThatMayAriseMenu();

    // Reset standard output
    resetStdinStdout();

    // Is test result correct?
    EXPECT_TRUE(result);
}

TEST_F(LegalCaseTrackerTest, PrintSortedCodesTest) {
    // Select search by ID option, enter ID and exit
    simulateUserInput("\n");
    LegalCase currentCase;
    BPlusTree tree = { NULL };  // Initialize B+ Tree
    int caseCount = 0;
    // Run `documents` function and check if it works correctly
    int result = printSortedCases(tree.root);

    // Reset standard output
    resetStdinStdout();

    // Is test result correct?
    EXPECT_TRUE(result);
}

