/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

TEST(WerdTest, StartsWithNoGuesses) {
  Werd game("Secret");
  EXPECT_EQ(0u, game.guesses());
}

TEST(WerdTest, GuessReturnsTrueOnlyForExactMatch) {
  Werd exact("Secret");
  EXPECT_TRUE(exact.guess("Secret"));

  Werd mismatch("Secret");
  EXPECT_FALSE(mismatch.guess("Secmet"));

  Werd wrongLength("Secret");
  EXPECT_FALSE(wrongLength.guess("Sec"));

  Werd caseMismatch("Secret");
  EXPECT_FALSE(caseMismatch.guess("secret"));
}

TEST(WerdTest, DistanceCountsDifferingPositions) {
  Werd game("Secret");
  EXPECT_EQ(0u, game.distance("Secret"));
  EXPECT_EQ(1u, game.distance("Secmet"));
  EXPECT_EQ(1u, game.distance("secret"));
  EXPECT_EQ(2u, game.distance("Sxcxet"));
  EXPECT_EQ(1u, game.distance("Secxet"));
}

TEST(WerdTest, DistanceIsSecretLengthForDifferentLengths) {
  Werd game("Secret");
  EXPECT_EQ(6u, game.distance(""));
  EXPECT_EQ(6u, game.distance("Sec"));
  EXPECT_EQ(6u, game.distance("SecretWord"));

  Werd empty("");
  EXPECT_EQ(0u, empty.distance(""));
  EXPECT_EQ(0u, empty.distance("x"));
}

TEST(WerdTest, SameLengthGuessesBelowLimitAreCounted) {
  Werd game("four");
  EXPECT_FALSE(game.guess("five"));
  EXPECT_EQ(1u, game.guesses());

  EXPECT_FALSE(game.guess("Se"));
  EXPECT_EQ(1u, game.guesses());

  EXPECT_TRUE(game.guess("four"));
  EXPECT_EQ(2u, game.guesses());
}

TEST(WerdTest, GuessCountStopsAtSecretLength) {
  Werd game("ab");

  EXPECT_FALSE(game.guess("xx"));
  EXPECT_EQ(1u, game.guesses());
  EXPECT_FALSE(game.guess("yy"));
  EXPECT_EQ(2u, game.guesses());
  EXPECT_FALSE(game.guess("zz"));
  EXPECT_EQ(2u, game.guesses());

  EXPECT_TRUE(game.guess("ab"));
  EXPECT_EQ(2u, game.guesses());
}

TEST(WerdTest, WrongLengthGuessesNeverCount) {
  Werd game("abc");

  EXPECT_FALSE(game.guess(""));
  EXPECT_FALSE(game.guess("ab"));
  EXPECT_FALSE(game.guess("abcd"));
  EXPECT_FALSE(game.guess("abcde"));
  EXPECT_EQ(0u, game.guesses());
}

TEST(WerdTest, EmptySecretHasNoGuessAllowance) {
  Werd game("");

  EXPECT_EQ(0u, game.guesses());
  EXPECT_EQ(0u, game.distance(""));
  EXPECT_TRUE(game.guess(""));
  EXPECT_FALSE(game.guess("x"));
  EXPECT_EQ(0u, game.guesses());
}
