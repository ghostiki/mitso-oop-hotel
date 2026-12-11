#pragma once
#include "hotel/booking.hpp"

namespace hotel {
class IBookingPolicy {
public:
    virtual ~IBookingPolicy() = default;
    virtual void validate(const Booking& candidate, const std::vector<Booking>& current) const = 0;
};

class NoOverlapPolicy final : public IBookingPolicy {
public:
    void validate(const Booking& candidate, const std::vector<Booking>& current) const override {
        for (const auto& booking : current) {
            if (!booking.cancelled() && booking.roomId() == candidate.roomId() && booking.overlaps(candidate))
                throw ConflictError("Номер уже забронирован на часть выбранного периода");
        }
    }
};
}
