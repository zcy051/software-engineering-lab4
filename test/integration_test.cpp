#include <gtest/gtest.h>

#include <string>

#include "booking_service.h"
#include "hotel_service.h"
#include "logger.h"
#include "store.h"
#include "user_service.h"

namespace hotel {
namespace {

TEST(IntegrationTest, BookingFullFlow) {
  Store store;
  store.LoadSeedData();
  Logger logger(&store);
  UserService user_service(&store, &logger);
  HotelService hotel_service(&store, &logger);
  BookingService booking_service(&store, &hotel_service, &logger);

  User* customer = user_service.Login("customer1", "cust123");
  ASSERT_NE(customer, nullptr);
  User* staff = user_service.Login("staff1", "staff123");
  ASSERT_NE(staff, nullptr);

  std::string bid;
  std::string err;
  ASSERT_TRUE(booking_service.CreateBooking(customer, 1, 20261120, 20261122,
                                            2, &bid, &err));
  Booking* booking = store.FindBookingById(bid);
  ASSERT_NE(booking, nullptr);
  EXPECT_EQ(booking->status, BookingStatus::kPending);

  ASSERT_TRUE(booking_service.ConfirmBooking(*staff, bid, &err));
  EXPECT_EQ(booking->status, BookingStatus::kConfirmed);

  ASSERT_TRUE(booking_service.CheckIn(*staff, bid, &err));
  EXPECT_EQ(booking->status, BookingStatus::kCheckedIn);

  ASSERT_TRUE(booking_service.CheckOut(*staff, bid, &err));
  EXPECT_EQ(booking->status, BookingStatus::kCheckedOut);
}

TEST(IntegrationTest, StockDecreaseThenRestore) {
  Store store;
  store.LoadSeedData();
  Logger logger(&store);
  UserService user_service(&store, &logger);
  HotelService hotel_service(&store, &logger);
  BookingService booking_service(&store, &hotel_service, &logger);

  User* customer = user_service.Login("customer1", "cust123");
  ASSERT_NE(customer, nullptr);

  Inventory* inv_before = store.FindInventory(1, 20261120);
  ASSERT_NE(inv_before, nullptr);
  int stock_before = inv_before->stock;

  std::string bid;
  std::string err;
  ASSERT_TRUE(booking_service.CreateBooking(customer, 1, 20261120, 20261122,
                                            2, &bid, &err));
  EXPECT_EQ(inv_before->stock, stock_before - 1);

  ASSERT_TRUE(booking_service.CancelBooking(*customer, bid, &err));
  EXPECT_EQ(inv_before->stock, stock_before);
}

}  // namespace
}  // namespace hotel
