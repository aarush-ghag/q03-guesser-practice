
/**
 * Unit Tests for Guesser class
 */

#include <gtest/gtest.h>
#include "Guesser.h"

class GuesserTest : public ::testing::Test
{
protected:
    GuesserTest() {}
    virtual ~GuesserTest() {}
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// FUNCTION #1: distance()

TEST(GuesserTest, identical_strings)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("abcde");

    ASSERT_EQ(0, actual);
}

TEST(GuesserTest, different_letter)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("abcdq");

    ASSERT_EQ(1, actual);
}

TEST(GuesserTest, length_increase_by_one)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("abcdef");

    ASSERT_EQ(1, actual);
}

TEST(GuesserTest, length_decrease_by_one)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("abcd");

    ASSERT_EQ(1, actual);
}

TEST(GuesserTest, max_length)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("abcdefghijkl");

    ASSERT_EQ(5, actual);
}

TEST(GuesserTest, secret_truncated_to_32)
{
    Guesser object("abcdefghijklmnopqrstuvwxyz1234567");

    unsigned int actual = object.distance("abcdefghijklmnopqrstuvwxyz123456");

    ASSERT_EQ(0, actual);
}

// FUNCTION #2: match()

TEST(GuesserTest, guess_matches_secret)
{
    Guesser object("Secret");

    ASSERT_TRUE(object.match("Secret"));
}

TEST(GuesserTest, character_differs_by_one)
{
    Guesser object("Secret");

    ASSERT_FALSE(object.match("Sxcret"));
}

TEST(GuesserTest, brute_force_locks_secret)
{
    Guesser object("Secret");

    ASSERT_FALSE(object.match("Secretxxx"));
    ASSERT_FALSE(object.match("Secret"));
}


// Empty string
TEST(GuesserTest, empty_guess)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("");

    ASSERT_EQ(5, actual);
}

// Multiple different characters
TEST(GuesserTest, multiple_different_characters)
{
    Guesser object("abcde");

    unsigned int actual = object.distance("abxyz");

    ASSERT_EQ(3, actual);
}

// Constructor: exactly at the limit
TEST(GuesserTest, secret_exactly_32_characters)
{
    Guesser object("abcdefghijklmnopqrstuvwxyz123456");

    unsigned int actual = object.distance("abcdefghijklmnopqrstuvwxyz123456");

    ASSERT_EQ(0, actual);
}

// Boundary: distance of exactly 2
TEST(GuesserTest, distance_two_does_not_lock)
{
    Guesser object("Secret");

    ASSERT_FALSE(object.match("Sxxret"));
    ASSERT_TRUE(object.match("Secret"));
}

// Three consecutive incorrect guesses
TEST(GuesserTest, three_wrong_guesses_lock_secret)
{
    Guesser object("Secret");

    ASSERT_FALSE(object.match("Sxcret"));
    ASSERT_FALSE(object.match("Sxcret"));
    ASSERT_FALSE(object.match("Sxcret"));

    ASSERT_FALSE(object.match("Secret"));
}

// Successful match resets remaining attempts
TEST(GuesserTest, successful_match_resets_attempts)
{
    Guesser object("Secret");

    ASSERT_FALSE(object.match("Sxcret"));
    ASSERT_FALSE(object.match("Sxcret"));

    ASSERT_TRUE(object.match("Secret"));

    ASSERT_FALSE(object.match("Sxcret"));
    ASSERT_FALSE(object.match("Sxcret"));

    ASSERT_TRUE(object.match("Secret"));
}
