#pragma once
#include <cstdint>
#include <compare>

template <typename Tag>
struct StrongId {
    std::uint64_t value{};
    auto operator<=>(const StrongId&) const = default;
};

using EmployeeId  = StrongId<struct EmployeeIdTag>;
using EnclosureId = StrongId<struct EnclosureIdTag>;
using AnimalId    = StrongId<struct AnimalIdTag>;
using RationId    = StrongId<struct RationIdTag>;
using MedEventId  = StrongId<struct MedEventIdTag>;

using RequestId = StrongId<struct RequestIdTag>;
