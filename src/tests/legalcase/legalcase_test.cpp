//#define ENABLE_LEGALCASE_TEST  // Uncomment this line to enable the Legalcase tests

#include "gtest/gtest.h"
#include "../../legalcase/header/legalcase.h"  // Adjust this include path based on your project structure

using namespace Coruh::Legalcase;

class LegalcaseTest : public ::testing::Test {
protected:
	void SetUp() override {
		// Setup test data
	}

	void TearDown() override {
		// Clean up test data
	}
};

TEST_F(LegalcaseTest, TestAdd) {
	double result = Legalcase::add(5.0, 3.0);
	EXPECT_DOUBLE_EQ(result, 8.0);
}

TEST_F(LegalcaseTest, TestSubtract) {
	double result = Legalcase::subtract(5.0, 3.0);
	EXPECT_DOUBLE_EQ(result, 2.0);
}

TEST_F(LegalcaseTest, TestMultiply) {
	double result = Legalcase::multiply(5.0, 3.0);
	EXPECT_DOUBLE_EQ(result, 15.0);
}

TEST_F(LegalcaseTest, TestDivide) {
	double result = Legalcase::divide(6.0, 3.0);
	EXPECT_DOUBLE_EQ(result, 2.0);
}

TEST_F(LegalcaseTest, TestDivideByZero) {
	EXPECT_THROW(Legalcase::divide(5.0, 0.0), std::invalid_argument);
}

/**
 * @brief The main function of the test program.
 *
 * @param argc The number of command-line arguments.
 * @param argv An array of command-line argument strings.
 * @return int The exit status of the program.
 */
int main(int argc, char** argv) {
#ifdef ENABLE_LEGALCASE_TEST
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
#else
	return 0;
#endif
}