#pragma once

#include <cstddef>
#include <functional>
#include <optional>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

struct LayerLoading {};
struct LayerUnavailable {};

template <typename Layer>
using LayerState = std::variant<LayerLoading, Layer, LayerUnavailable>;

template <typename Layer, auto... MemberPtrs>
class LayerLoader {
public:
    using State       = LayerState<Layer>;
    using OnState     = std::function<void(State)>;
    using Recipe      = std::function<void()>;

    template <auto Ptr>
    using MemberType = std::remove_cvref_t<decltype(std::declval<Layer>().*Ptr)>;

    using Hooks       = std::tuple<std::vector<std::function<void(const MemberType<MemberPtrs>&)>>...>;
    using LoadedParts = std::tuple<std::optional<MemberType<MemberPtrs>>...>;

    explicit LayerLoader(OnState onState)
        : m_onState(std::move(onState))
    {}

    template <typename Fn>
    void onReset(Fn&& fn) {
        m_onReset = std::forward<Fn>(fn);
    }

    template <auto TargetPtr, typename Fn>
    void onPart(Fn&& fn) {
        constexpr auto idx = indexOf<TargetPtr>();
        std::get<idx>(m_hooks).emplace_back(std::forward<Fn>(fn));
    }

    template <typename Fn>
    void start(Fn&& fn) {
        reset(true);
        m_recipe = std::forward<Fn>(fn);
        run();
    }

    void reload() {
        if (!m_isLoading && m_recipe) {
            reset(false);
            run();
        }
    }

    void cancel() {
        reset(true);
        returnState(LayerUnavailable{});
    }

    template <auto TargetPtr, typename T>
    void set(T&& value) {
        constexpr auto idx = indexOf<TargetPtr>();

        auto& slot = std::get<idx>(m_parts);
        slot = std::forward<T>(value);

        const bool isComplete = std::apply(
            [](const auto&... opt) { return (opt.has_value() && ...); },
            m_parts
        );

        if (isComplete) {
            Layer layer = std::apply(
                [](auto&... opt) { return Layer{ std::move(*opt)... }; },
                m_parts
            );
            reset(false);
            returnState(std::move(layer));
        } else {
            for (const auto& hook : std::get<idx>(m_hooks)) {
                if (hook) {
                    hook(*slot);
                }
            }
        }
    }

private:
    struct Match { std::size_t index{}; bool found{}; };

    template <auto TargetPtr, auto Ptr>
    static constexpr void tryMatch(Match& match, std::size_t i) {
        if constexpr (std::is_same_v<decltype(TargetPtr), decltype(Ptr)>) {
            if (TargetPtr == Ptr) {
                match.index = i;
                match.found = true;
            }
        }
    }

    template <auto TargetPtr, std::size_t... Is>
    static constexpr Match matchImpl(std::index_sequence<Is...>) {
        Match result{};
        (LayerLoader::tryMatch<TargetPtr, MemberPtrs>(result, Is), ...);
        return result;
    }

    template <auto TargetPtr>
    static constexpr std::size_t indexOf() {
        constexpr Match match = matchImpl<TargetPtr>(
            std::make_index_sequence<sizeof...(MemberPtrs)>{});
        static_assert(match.found, "TargetPtr is not a part of this LayerLoader");
        return match.index;
    }

    void returnState(auto&& state) {
        if (m_onState) {
            m_onState(std::forward<decltype(state)>(state));
        }
    }

    void run() {
        m_isLoading = true;
        returnState(LayerLoading{});
        if (m_recipe) {
            m_recipe();
        }
    }

    void reset(bool hard = true) {
        m_isLoading = false;
        m_parts = {};
        if (hard) {
            m_recipe = nullptr;
            if (m_onReset) {
                m_onReset();
            }
        }
    }

    bool m_isLoading = false;
    LoadedParts m_parts;
    Hooks m_hooks;
    Recipe m_recipe;
    Recipe m_onReset;
    OnState m_onState;
};
