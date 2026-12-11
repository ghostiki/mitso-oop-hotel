#include "hotel/guest.hpp"
#include "hotel/journal.hpp"
#include <iostream>

int main() {
    auto guest = std::make_shared<const hotel::Guest>("G1", "Анна");
    const hotel::BookingLink booking(guest);
    {
        hotel::Journal journal("hotel.log");
        journal.write(booking.guest()->name());
        std::cout << "Владельцев гостя: " << guest.use_count() << '\n';
    }
    guest.reset();
    std::cout << "Владельцев после удаления: " << booking.guest().use_count() << '\n';
}
