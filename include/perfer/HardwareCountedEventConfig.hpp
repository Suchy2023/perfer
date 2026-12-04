#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>
namespace hardware
{
    enum class HardwareCountedEventConfigFlags : uint8_t
    {
        disabled = 1 << 0,
        pinned = 1 << 1,
        exclusive = 1 << 2
    };

    enum class HardwareCountedEventConfigOutputOptions : uint8_t
    {
        total_time_enabled = 1 << 0,
        total_time_running = 1 << 1,
        id = 1 << 2
    };

    class HardwareCountedEventConfig
    {
        public:
            constexpr void add_flag(HardwareCountedEventConfigFlags flag) noexcept
            {
                set_flag(flag, true);
            };

            constexpr void add_output_option(HardwareCountedEventConfigOutputOptions option)
            {
                set_output_option(option, true);
            };

            [[nodiscard]]
            constexpr bool
            has_output_option(HardwareCountedEventConfigOutputOptions option) const noexcept
            {
                return std::to_integer<bool>(m_options & std::byte{std::to_underlying(option)});
            };

            [[nodiscard]]
            constexpr bool has_flag(HardwareCountedEventConfigFlags flag) const noexcept
            {
                return std::to_integer<bool>(m_flags & std::byte{std::to_underlying(flag)});
            };

        private:
            std::byte m_flags{0};
            std::byte m_options{0};

            constexpr void set_flag(HardwareCountedEventConfigFlags flag, bool value) noexcept
            {
                if (value)
                {
                    m_flags |= std::byte{std::to_underlying(flag)};
                }
                else
                {
                    m_flags = m_flags & ~std::byte{std::to_underlying(flag)};
                };
            };

            constexpr void set_output_option(HardwareCountedEventConfigOutputOptions option,
                                             bool value) noexcept
            {
                if (value)
                {
                    m_options |= std::byte{std::to_underlying(option)};
                }
                else
                {
                    m_options &= ~std::byte{std::to_underlying(option)};
                };
            };
    };

    static_assert(
        []()
        {
            HardwareCountedEventConfig config{};

            config.add_output_option(HardwareCountedEventConfigOutputOptions::total_time_enabled);

            if (!config.has_output_option(
                    HardwareCountedEventConfigOutputOptions::total_time_enabled))
            {
                return false;
            };

            return true;
        }());
}; // namespace hardware
