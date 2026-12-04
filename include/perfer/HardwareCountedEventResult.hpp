#pragma once

#include "HardwareCountedEventConfig.hpp"
#include "perfer/internal.hpp"
#include <algorithm>
#include <array>
#include <cerrno>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <unistd.h>
#include <vector>
namespace hardware
{
    class HardwareCountedEventResult
    {
        public:
            HardwareCountedEventResult(int fd, HardwareCountedEventConfig config) noexcept(false)
            {
                std::array<uint64_t, 128> buffer{};

                const auto read_bytes{read(fd, buffer.begin(), buffer.size() * sizeof(uint64_t))};

                if (read_bytes == -1)
                {
                    throw std::runtime_error{perfer::internal::get_read_err_cause(errno)};
                };

                perfer::internal::DCOUT("Read bytes: ", read_bytes);

                auto range_begin{buffer.begin()};

                auto range_end{buffer.begin() + (read_bytes / 8)};

                for (auto d : std::ranges::subrange(range_begin, range_end))
                {
                    perfer::internal::DCOUT("value: ", d);
                };

                if (std::ranges::distance(range_begin, range_end) < 1)
                {
                    throw std::logic_error{"Empty range"};
                };

                auto values_range{std::ranges::subrange(range_begin, range_end)};

                if (values_range.empty())
                {
                    throw std::logic_error{"Empty range"};
                };

                uint64_t n_events{*values_range.begin()};

                values_range.advance(1);

                if (values_range.begin() != values_range.end())
                {
                    if (config.has_output_option(
                            HardwareCountedEventConfigOutputOptions::total_time_enabled))
                    {
                        m_time_enabled = *values_range.begin();

                        values_range.advance(1);
                    }
                };

                if (values_range.begin() != values_range.end())
                {
                    if (config.has_output_option(
                            HardwareCountedEventConfigOutputOptions::total_time_running))
                    {
                        m_time_running = *values_range.begin();
                        values_range.advance(1);
                    };
                };

                for (size_t i{0ul}; i < n_events; i++)
                {
                    auto event_value{*values_range.begin()};
                    values_range.advance(1);

                    if (config.has_output_option(HardwareCountedEventConfigOutputOptions::id))
                    {
                        auto event_id{*values_range.begin()};
                        values_range.advance(1);
                    };

                    m_results.emplace_back(std::move(event_value));
                };
            };

            [[nodiscard]]
            uint64_t get_at(size_t index) const noexcept(false)
            {
                if (m_results.empty())
                {
                    throw std::logic_error{"Empty results"};
                };

                if (index > m_results.size() - 1)
                {
                    throw std::logic_error{"Index out of bounds"};
                };

                return m_results.at(index);
            }

        private:
            std::vector<uint64_t> m_results{};
            uint64_t m_time_enabled{};
            uint64_t m_time_running{};
    };
}; // namespace hardware
