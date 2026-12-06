#pragma once
#include <QObject>
#include <QString>
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <tuple>
#include <type_traits>
#include <utility>
#include "Core/Entities/Ids.hpp"

#define REQUEST_GROUP(EnumName, MemberName, ...) \
    enum class EnumName { __VA_ARGS__, Count }; \
    RequestGroup<EnumName> MemberName;


template <typename E>
concept RequestEnum = std::is_enum_v<E> && requires {
    { E::Count } -> std::convertible_to<E>;
};

class Session : public QObject {
    Q_OBJECT
public:
    ~Session() override = default;

signals:
    void errorOccurred(const QString& message);

protected:
    explicit Session(QObject* parent = nullptr)
        : QObject(parent)
    {}

    struct RequestSlot {
        RequestId id{0};
        bool inFlight{false};

        void reset() noexcept {
            id = RequestId{0};
            inFlight = false;
        }

        [[nodiscard]] bool accept(RequestId responseId) noexcept {
            if (!inFlight || id.value == 0 || id != responseId) {
                return false;
            }
            reset();
            return true;
        }
    };

    RequestId track(RequestSlot& slot) noexcept {
        slot.id = RequestId{++m_lastRequestId};
        slot.inFlight = true;
        return slot.id;
    }

    template <RequestEnum Enum>
    class RequestGroup {
    public:
        RequestSlot& operator[](Enum key) noexcept {
            return m_slots[static_cast<std::size_t>(key)];
        }

        const RequestSlot& operator[](Enum key) const noexcept {
            return m_slots[static_cast<std::size_t>(key)];
        }

        [[nodiscard]] std::optional<Enum> acceptAny(RequestId responseId) noexcept {
            for (std::size_t i = 0; i < m_slots.size(); ++i) {
                if (m_slots[i].accept(responseId)) {
                    return static_cast<Enum>(i);
                }
            }
            return std::nullopt;
        }

        void resetAll() noexcept {
            std::ranges::for_each(m_slots, &RequestSlot::reset);
        }

    private:
        std::array<RequestSlot, static_cast<std::size_t>(Enum::Count)> m_slots{};
    };

private:
    std::uint64_t m_lastRequestId{0};
};

#define REQUEST_GROUP(Name, Member, ...)          \
    enum class Name { __VA_ARGS__, Count };       \
    RequestGroup<Name> Member;
