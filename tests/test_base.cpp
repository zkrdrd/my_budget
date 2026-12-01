#include <gtest/gtest.h>
#include <limits>
#include <base_vallet.hpp>

class BaseTest : public ::testing::Test {
protected:
    BaseVallet b;
};

// ---------- get_balance ----------
TEST_F(BaseTest, InitialBalanceIsZero) {
    EXPECT_FLOAT_EQ(b.get_balance(), 0.0f);
}

TEST_F(BaseTest, GetBalanceReturnsFloatFromInt) {
    b.set_balance(42);
    EXPECT_FLOAT_EQ(b.get_balance(), 42.0f);
    EXPECT_TRUE(( std::is_same_v< decltype( b.get_balance() ), float > ));
}

// ---------- set_balance ----------
TEST_F(BaseTest, SetBalanceUpdatesValue) {
    b.set_balance(100);
    EXPECT_FLOAT_EQ(b.get_balance(), 100.0f);
}

TEST_F(BaseTest, SetBalanceReturnsValue) {
    EXPECT_EQ(b.set_balance(42), 42);
}

TEST_F(BaseTest, SetBalanceAcceptsDifferentIntegerTypes) {
    EXPECT_EQ(b.set_balance(static_cast<short>(7)), static_cast<short>(7));
    EXPECT_EQ(b.set_balance(static_cast<long>(123)), 123L);
    EXPECT_EQ(b.set_balance(static_cast<char>(5)), static_cast<char>(5));
    EXPECT_FLOAT_EQ(b.get_balance(), 5.0f);
}

TEST_F(BaseTest, SetBalanceOverwritesPrevious) {
    b.set_balance(1000);
    b.set_balance(1);
    EXPECT_FLOAT_EQ(b.get_balance(), 1.0f);
}

// ---------- add_balance ----------
TEST_F(BaseTest, AddBalanceIncreases) {
    b.set_balance(100);
    b.add_balance(50);
    EXPECT_FLOAT_EQ(b.get_balance(), 150.0f);
}

TEST_F(BaseTest, AddBalanceReturnsNewBalance) {
    b.set_balance(10);
    EXPECT_EQ(b.add_balance(5), 15);
}

TEST_F(BaseTest, AddBalanceToEmpty) {
    b.add_balance(7);
    EXPECT_FLOAT_EQ(b.get_balance(), 7.0f);
}

// ---------- minus_balance ----------
TEST_F(BaseTest, MinusBalanceDecreases) {
    b.set_balance(100);
    b.minus_balance(30);
    EXPECT_FLOAT_EQ(b.get_balance(), 70.0f);
}

TEST_F(BaseTest, MinusBalanceReturnsNewBalance) {
    b.set_balance(10);
    EXPECT_EQ(b.minus_balance(3), 7);
}

TEST_F(BaseTest, MinusBalanceCanGoNegative) {
    b.set_balance(10);
    b.minus_balance(20);
    EXPECT_FLOAT_EQ(b.get_balance(), -10.0f);
}

// ---------- цепочки операций ----------
TEST_F(BaseTest, ChainedOperations) {
    b.set_balance(100);
    b.add_balance(50);
    b.minus_balance(25);
    b.add_balance(5);
    EXPECT_FLOAT_EQ(b.get_balance(), 130.0f);
}

TEST_F(BaseTest, SetThenAddThenMinusEqualsIdentity) {
    b.set_balance(123);
    b.add_balance(77);
    b.minus_balance(77);
    EXPECT_FLOAT_EQ(b.get_balance(), 123.0f);
}

// ---------- граничные значения ----------
TEST_F(BaseTest, SetZero) {
    b.set_balance(500);
    b.set_balance(0);
    EXPECT_FLOAT_EQ(b.get_balance(), 0.0f);
}

TEST_F(BaseTest, LargeValueWithinIntRange) {
    b.set_balance(std::numeric_limits<int>::max());
    EXPECT_FLOAT_EQ(b.get_balance(),
                    static_cast<float>(std::numeric_limits<int>::max()));
}

TEST_F(BaseTest, AddZeroIsNoop) {
    b.set_balance(99);
    b.add_balance(0);
    EXPECT_FLOAT_EQ(b.get_balance(), 99.0f);
}

TEST_F(BaseTest, MinusZeroIsNoop) {
    b.set_balance(99);
    b.minus_balance(0);
    EXPECT_FLOAT_EQ(b.get_balance(), 99.0f);
}

// ---------- наследование (проверка protected-поля) ----------
class DerivedProbe : public BaseVallet {
public:
    int peek() const { return balance_; }
};

TEST(ProtectedAccessTest, DerivedCanSeeBalance) {
    DerivedProbe d;
    d.set_balance(77);
    EXPECT_EQ(d.peek(), 77);
}