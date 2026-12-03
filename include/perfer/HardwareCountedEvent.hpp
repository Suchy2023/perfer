#pragma once

#include "HardwareCountedEventConfig.hpp"
#include <initializer_list>
#include <linux/perf_event.h>
namespace hardware
{
    class HardwareCountedEvent
    {
        public:
            constexpr HardwareCountedEvent(const perf_event_attr &event) noexcept
                : m_event{event} {};

            perf_event_attr m_event{};

            constexpr void set_fd(int fd) noexcept { m_fd = fd; };

            constexpr void apply_config(const HardwareCountedEventConfig &config) noexcept
            {
                if (config.has_flag(HardwareCountedEventConfigFlags::disabled))
                {
                    m_event.disabled = true;
                };
                if (config.has_flag(HardwareCountedEventConfigFlags::exclusive))
                {
                    m_event.exclusive = true;
                };
                if (config.has_flag(HardwareCountedEventConfigFlags::pinned))
                {
                    m_event.pinned = true;
                };

                if (config.has_output_option(
                        HardwareCountedEventConfigOutputOptions::total_time_enabled))
                {
                    m_event.read_format |= PERF_FORMAT_TOTAL_TIME_ENABLED;
                };
                if (config.has_output_option(
                        HardwareCountedEventConfigOutputOptions::total_time_running))
                {
                    m_event.read_format |= PERF_FORMAT_TOTAL_TIME_RUNNING;
                };
                if (config.has_output_option(HardwareCountedEventConfigOutputOptions::id))
                {
                    m_event.read_format |= PERF_FORMAT_ID;
                };
            };

        private:
            int m_fd{};
    };
}; // namespace hardware
