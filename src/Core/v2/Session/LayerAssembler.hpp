#pragma once
#include <concepts>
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

template <typename Layer, typename... Parts>
class LayerLoader {
public:
    using OnState     = std::function<void(const LayerState<Layer>&)>;
    using Recipe      = std::function<void()>;
    using Hooks       = std::tuple<std::vector<std::function<void(const Parts&)>>...>;
    using LoadedParts = std::tuple<std::optional<Parts>...>;

    explicit LayerLoader(OnState onState)
        : m_onState(std::move(onState))
    {}

    template <typename Fn>
    void onReset(Fn&& fn) {
        m_onReset = std::forward<Fn>(fn);
    }

    template <auto Key, typename Fn>
    void onPart(Fn&& fn) {
        constexpr auto idx = static_cast<std::size_t>(Key);
        static_assert(idx < sizeof...(Parts), "Key out of range");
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

    template <auto Key, typename T>
        requires (!std::same_as<std::decay_t<T>, std::nullopt_t>)
    void set(T&& value) {
        constexpr auto idx = static_cast<std::size_t>(Key);
        static_assert(idx < sizeof...(Parts), "Key out of range");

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

    template <typename T>
        requires (sizeof...(Parts) == 1)
    void set(T&& value) {
        set<0>(std::forward<T>(value));
    }

private:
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
