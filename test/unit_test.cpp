#include <gtest/gtest.h>

#include "models.h"

namespace hotel {
namespace {

TEST(DateTest, ValidNormal) {
  EXPECT_TRUE(IsValidDate(20261120));
}

TEST(DateTest, InvalidMonth) {
  EXPECT_FALSE(IsValidDate(20261320));
}

TEST(DateTest, InvalidDay) {
  EXPECT_FALSE(IsValidDate(20260431));
}

TEST(DateTest, LeapYearFeb29) {
  EXPECT_TRUE(IsValidDate(20240229));
}

TEST(DateTest, NonLeapYearFeb29) {
  EXPECT_FALSE(IsValidDate(20250229));
}

TEST(DateTest, NextDayNormal) {
  EXPECT_EQ(NextDay(20261120), 20261121);
}

TEST(DateTest, NextDayMonthEnd) {
  EXPECT_EQ(NextDay(20261130), 20261201);
}

TEST(DateTest, NextDayYearEnd) {
  EXPECT_EQ(NextDay(20261231), 20270101);
}

TEST(DateTest, DaysBetweenTwoNights) {
  EXPECT_EQ(DaysBetween(20261120, 20261122), 2);
}

TEST(DateTest, DateToStringFormat) {
  EXPECT_EQ(DateToString(20261120), "2026-11-20");
}

TEST(DateTest, ParseDateDashed) {
  EXPECT_EQ(ParseDate("2026-11-20"), 20261120);
}

TEST(StatusTest, PendingToConfirmedAllowed) {
  EXPECT_TRUE(IsAllowedTransition(BookingStatus::kPending,
                                  BookingStatus::kConfirmed));
}

TEST(StatusTest, PendingToCheckedInForbidden) {
  EXPECT_FALSE(IsAllowedTransition(BookingStatus::kPending,
                                   BookingStatus::kCheckedIn));
}

TEST(StatusTest, CheckedInToCancelledForbidden) {
  EXPECT_FALSE(IsAllowedTransition(BookingStatus::kCheckedIn,
                                   BookingStatus::kCancelled));
}

TEST(StatusTest, CheckedOutIsTerminal) {
  EXPECT_FALSE(IsAllowedTransition(BookingStatus::kCheckedOut,
                                   BookingStatus::kConfirmed));
}

TEST(StatusTest, RoleToStringCustomer) {
  EXPECT_EQ(RoleToString(Role::kCustomer), "顾客");
}

}  // namespace
}  // namespace hotel
