

#include "HardwareCountedEvent.hpp"
#include "HardwareCountedEventConfig.hpp"
#include "perfer/internal.hpp"
#include <cerrno>
#include <concepts>
#include <cstdio>
#include <linux/perf_event.h>
#include <list>
#include <memory>
#include "HardwareCountedEventResult.hpp"
#include <ranges>
#include <sched.h>
#include <stdexcept>
#include <sys/ioctl.h>
#include <type_traits>
#include <vector>

namespace hardware
{
    template <typename T>
    concept RangeRefHardwareCountedEvent =
        std::same_as<std::ranges::range_reference_t<T>,
                     std::add_lvalue_reference_t<HardwareCountedEvent>>;

    template <typename T>
    concept HardwareCountedEventRange = requires(T t) {
        requires std::ranges::forward_range<T>;
        requires RangeRefHardwareCountedEvent<T>;
    };

    static_assert(HardwareCountedEventRange<std::vector<HardwareCountedEvent>>);
    static_assert(HardwareCountedEventRange<std::vector<HardwareCountedEvent> &>);
    static_assert(HardwareCountedEventRange<std::list<HardwareCountedEvent>>);
    static_assert(!HardwareCountedEventRange<const std::vector<HardwareCountedEvent> &>);
    static_assert(!HardwareCountedEventRange<std::span<const HardwareCountedEvent>>);
    static_assert(!HardwareCountedEventRange<std::vector<int>>);

    static const auto open_fd = [](perf_event_attr *event_attr, pid_t pid, int cpu, int group_fd,
                                   unsigned long flags) noexcept(false) -> int
    {
        auto copy{*event_attr};

        auto result{perfer::internal::perf_event_open(event_attr, pid, cpu, group_fd, flags)};

        if (result == -1)
        {
            throw std::runtime_error{perfer::internal::get_peo_err_cause(errno, copy, event_attr)};
        };

        return static_cast<int>(result);
    };

    class HardwareCountedEventRunner
    {
        public:
            explicit HardwareCountedEventRunner(const std::vector<HardwareCountedEvent> &events,
                                                HardwareCountedEventConfig config, pid_t pid,
                                                int cpu) noexcept(false)
                : m_events{events}, m_config{config}, m_pid{pid}, m_cpu{cpu}
            {
                if (events.size() == 0)
                {
                    throw std::logic_error{"Cannot run with 0 events!"};
                };

                open_leader_fd(m_events.front());

                if (events.size() > 1)
                {
                    open_child_fd(std::ranges::subrange{m_events.begin() + 1, m_events.end()});
                };
            };

            void start() noexcept(true)
            {
                ioctl(m_group_fd, PERF_EVENT_IOC_ENABLE);
                /*if (result == -1)
                {
                    perror("");
                    throw std::runtime_error{"Error during HarwdareCountedEventRunner.start()"};
                };*/
            };

            void stop() noexcept(true)
            {
                ioctl(m_group_fd, PERF_EVENT_IOC_DISABLE);

                /*if (result == -1)
                {
                    throw std::runtime_error{"Error during HardwareCountedEventRunner.stop()"};
                };*/
            };

            [[nodiscard]] HardwareCountedEventResult get_result() noexcept(true)
            {
                return HardwareCountedEventResult{m_group_fd, m_config};
            };

        private:
            std::vector<HardwareCountedEvent> m_events{};
            HardwareCountedEventConfig m_config{};
            int m_group_fd{};
            pid_t m_pid{};
            int m_cpu{};

            void open_leader_fd(HardwareCountedEvent &event) noexcept(false)
            {
                // For simplicity, we always use gropu events even with single one
                event.m_event.read_format |= PERF_FORMAT_GROUP;
                // Don't start counting immediatelly
                event.m_event.disabled = true;

                // Apply user specified config (flags and output format)
                event.apply_config(m_config);

                const int fd{open_fd(std::addressof(event.m_event), m_pid, m_cpu, -1, 0)};

                event.set_fd(fd);

                m_group_fd = fd;
            };

            void open_child_fd(HardwareCountedEventRange auto &&events) noexcept(false)
            {
                for (HardwareCountedEvent &event : events)
                {
                    const auto fd{
                        open_fd(std::addressof(event.m_event), m_pid, m_cpu, m_group_fd, 0)};

                    event.set_fd(fd);
                };
            };
    };
}; // namespace hardware
