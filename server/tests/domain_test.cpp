#include "hotel/room_factory.hpp"
#include "hotel/service.hpp"
#include <atomic>
#include <latch>
#include <thread>
#include <gtest/gtest.h>

using namespace hotel;

TEST(RoomTest, AcceptsBounds) {
    EXPECT_EQ(RoomFactory::create("standard", "101", "Standard", 1, 1)->capacity(), 1);
    EXPECT_EQ(RoomFactory::create("suite", "A8", "Suite", 8, 10000)->price(), 10000);
}
TEST(RoomTest, RejectsWhitespaceName) {
    EXPECT_THROW(RoomFactory::create("standard", "101", "  ", 1, 1), ValidationError);
}
TEST(RoomTest, RejectsCapacityOutsideBounds) {
    EXPECT_THROW(RoomFactory::create("standard", "101", "Standard", 0, 1), ValidationError);
    EXPECT_THROW(RoomFactory::create("standard", "101", "Standard", 9, 1), ValidationError);
}
TEST(RoomTest, RejectsPriceOutsideBounds) {
    EXPECT_THROW(RoomFactory::create("standard", "101", "Standard", 1, 0), ValidationError);
    EXPECT_THROW(RoomFactory::create("standard", "101", "Standard", 1, 10001), ValidationError);
}
TEST(BookingTest, RejectsBadDates) {
    EXPECT_THROW(Booking("B1", "101", "G1", "2027-02-29", "2027-03-01"), ValidationError);
    EXPECT_THROW(Booking("B1", "101", "G1", "2027-03-01", "2027-03-01"), ValidationError);
    EXPECT_THROW(Booking("B1", "101", "G1", "2027-03-02", "2027-03-01"), ValidationError);
    EXPECT_NO_THROW(Booking("B1", "101", "G1", "2028-02-29", "2028-03-01"));
}
class BookingServiceTest : public testing::Test {
protected:
    InMemoryRoomRepository rooms;
    NoOverlapPolicy policy;
    HotelService service{rooms, policy};
    void SetUp() override {
        service.addRoom(RoomFactory::create("standard", "101", "Room 1", 1, 75));
        service.addRoom(RoomFactory::create("comfort", "102", "Room 2", 2, 120));
        service.addGuest(std::make_shared<const Guest>("G1", "Anna"));
        service.addGuest(std::make_shared<const Guest>("G2", "Max"));
    }
};
TEST_F(BookingServiceTest, RejectsIntersectingDatesForSameRoom) {
    service.reserve("101", "G1", "2027-01-10", "2027-01-13");
    EXPECT_THROW(service.reserve("101", "G2", "2027-01-09", "2027-01-11"), ConflictError);
    EXPECT_THROW(service.reserve("101", "G2", "2027-01-11", "2027-01-12"), ConflictError);
}
TEST_F(BookingServiceTest, AcceptsAdjacentAndDifferentRoom) {
    service.reserve("101", "G1", "2027-01-10", "2027-01-13");
    EXPECT_NO_THROW(service.reserve("101", "G2", "2027-01-13", "2027-01-14"));
    EXPECT_NO_THROW(service.reserve("102", "G2", "2027-01-10", "2027-01-13"));
}
TEST_F(BookingServiceTest, CancellingFreesDates) {
    const auto booking = service.reserve("101", "G1", "2027-01-10", "2027-01-13");
    EXPECT_TRUE(service.cancel(booking.id()).cancelled());
    EXPECT_THROW(service.cancel(booking.id()), ConflictError);
    EXPECT_NO_THROW(service.reserve("101", "G2", "2027-01-10", "2027-01-13"));
}
TEST_F(BookingServiceTest, RejectsUnknownRoomOrGuest) {
    EXPECT_THROW(service.reserve("404", "G1", "2027-01-10", "2027-01-13"), NotFoundError);
    EXPECT_THROW(service.reserve("101", "G9", "2027-01-10", "2027-01-13"), NotFoundError);
}
TEST_F(BookingServiceTest, OnlyOneConcurrentReservationSucceeds) {
    std::latch ready(2);
    std::atomic<int> accepted = 0, conflicts = 0;
    const auto reserve = [&] {
        ready.arrive_and_wait();
        try {
            service.reserve("101", "G1", "2027-01-10", "2027-01-13");
            ++accepted;
        } catch (const ConflictError&) { ++conflicts; }
    };
    {
        std::jthread first(reserve), second(reserve);
    }
    EXPECT_EQ(accepted.load(), 1);
    EXPECT_EQ(conflicts.load(), 1);
    EXPECT_EQ(service.bookings().size(), 1u);
}
