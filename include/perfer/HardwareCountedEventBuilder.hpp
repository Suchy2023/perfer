#pragma once

#include "HardwareCountedEvent.hpp"
#include <cassert>
#include <concepts>
#include <cstdint>
#include <linux/perf_event.h>
#include <type_traits>
#include <utility>

namespace hardware
{
    namespace detail
    {
        // at this scope, we want inline constexpr since we don't want these to be duplicated across
        // multiple TUs at the function level scope we would probably want static constexpr
        inline constexpr auto L1D = PERF_COUNT_HW_CACHE_L1D;
        inline constexpr auto L1I = PERF_COUNT_HW_CACHE_L1I;
        inline constexpr auto LL = PERF_COUNT_HW_CACHE_LL;
        inline constexpr auto DTLB = PERF_COUNT_HW_CACHE_DTLB;
        inline constexpr auto ITLB = PERF_COUNT_HW_CACHE_ITLB;
        inline constexpr auto BPU = PERF_COUNT_HW_CACHE_BPU;
        inline constexpr auto NODE = PERF_COUNT_HW_CACHE_NODE;

        inline constexpr auto READ = PERF_COUNT_HW_CACHE_OP_READ;
        inline constexpr auto WRITE = PERF_COUNT_HW_CACHE_OP_WRITE;
        inline constexpr auto PREFETCH = PERF_COUNT_HW_CACHE_OP_PREFETCH;

        inline constexpr auto ACCESS = PERF_COUNT_HW_CACHE_RESULT_ACCESS;
        inline constexpr auto MISS = PERF_COUNT_HW_CACHE_RESULT_MISS;

        [[nodiscard]]
        consteval uint64_t build_cache_event(perf_hw_cache_id id, perf_hw_cache_op_id op_id,
                                             perf_hw_cache_op_result_id op_result_id) noexcept
        {
            return (static_cast<uint64_t>(id)) | (static_cast<uint64_t>(op_id) << 8) |
                   (static_cast<uint64_t>(op_result_id) << 16);
        };

    } // namespace detail

    enum class HardwareCacheEventConfig : uint64_t
    {
        l1d_read_accesses = detail::build_cache_event(detail::L1D, detail::READ, detail::ACCESS),
        l1d_read_misses = detail::build_cache_event(detail::L1D, detail::READ, detail::MISS),
        l1d_write_accesses = detail::build_cache_event(detail::L1D, detail::WRITE, detail::ACCESS),
        l1d_write_misses = detail::build_cache_event(detail::L1D, detail::WRITE, detail::MISS),
        l1d_prefetch_accesses =
            detail::build_cache_event(detail::L1D, detail::PREFETCH, detail::ACCESS),
        l1d_prefetch_misses =
            detail::build_cache_event(detail::L1D, detail::PREFETCH, detail::MISS),

        l1i_read_accesses = detail::build_cache_event(detail::L1I, detail::READ, detail::ACCESS),
        l1i_read_misses = detail::build_cache_event(detail::L1I, detail::READ, detail::MISS),
        l1i_write_accesses = detail::build_cache_event(detail::L1I, detail::WRITE, detail::ACCESS),
        l1i_write_misses = detail::build_cache_event(detail::L1I, detail::WRITE, detail::MISS),
        l1i_prefetch_accesses =
            detail::build_cache_event(detail::L1I, detail::PREFETCH, detail::ACCESS),
        l1i_prefetch_misses =
            detail::build_cache_event(detail::L1I, detail::PREFETCH, detail::MISS),

        // Last-level cache
        ll_read_accesses = detail::build_cache_event(detail::LL, detail::READ, detail::ACCESS),
        ll_read_misses = detail::build_cache_event(detail::LL, detail::READ, detail::MISS),
        ll_write_accesses = detail::build_cache_event(detail::LL, detail::WRITE, detail::ACCESS),
        ll_write_misses = detail::build_cache_event(detail::LL, detail::WRITE, detail::MISS),
        ll_prefetch_accesses =
            detail::build_cache_event(detail::LL, detail::PREFETCH, detail::ACCESS),
        ll_prefetch_misses = detail::build_cache_event(detail::LL, detail::PREFETCH, detail::MISS),

        dtlb_read_accesses = detail::build_cache_event(detail::DTLB, detail::READ, detail::ACCESS),
        dtlb_read_misses = detail::build_cache_event(detail::DTLB, detail::READ, detail::MISS),
        dtlb_write_accesses =
            detail::build_cache_event(detail::DTLB, detail::WRITE, detail::ACCESS),
        dtlb_write_misses = detail::build_cache_event(detail::DTLB, detail::WRITE, detail::MISS),
        dtlb_prefetch_accesses =
            detail::build_cache_event(detail::DTLB, detail::PREFETCH, detail::ACCESS),
        dtlb_prefetch_misses =
            detail::build_cache_event(detail::DTLB, detail::PREFETCH, detail::MISS),

        itlb_read_accesses = detail::build_cache_event(detail::ITLB, detail::READ, detail::ACCESS),
        itlb_read_misses = detail::build_cache_event(detail::ITLB, detail::READ, detail::MISS),
        itlb_write_accesses =
            detail::build_cache_event(detail::ITLB, detail::WRITE, detail::ACCESS),
        itlb_write_misses = detail::build_cache_event(detail::ITLB, detail::WRITE, detail::MISS),
        itlb_prefetch_accesses =
            detail::build_cache_event(detail::ITLB, detail::PREFETCH, detail::ACCESS),
        itlb_prefetch_misses =
            detail::build_cache_event(detail::ITLB, detail::PREFETCH, detail::MISS),

        bpu_read_accesses = detail::build_cache_event(detail::BPU, detail::READ, detail::ACCESS),
        bpu_read_misses = detail::build_cache_event(detail::BPU, detail::READ, detail::MISS),
        bpu_write_accesses = detail::build_cache_event(detail::BPU, detail::WRITE, detail::ACCESS),
        bpu_write_misses = detail::build_cache_event(detail::BPU, detail::WRITE, detail::MISS),
        bpu_prefetch_accesses =
            detail::build_cache_event(detail::BPU, detail::PREFETCH, detail::ACCESS),
        bpu_prefetch_misses =
            detail::build_cache_event(detail::BPU, detail::PREFETCH, detail::MISS),

        node_read_accesses = detail::build_cache_event(detail::NODE, detail::READ, detail::ACCESS),
        node_read_misses = detail::build_cache_event(detail::NODE, detail::READ, detail::MISS),
        node_write_accesses =
            detail::build_cache_event(detail::NODE, detail::WRITE, detail::ACCESS),
        node_write_misses = detail::build_cache_event(detail::NODE, detail::WRITE, detail::MISS),
        node_prefetch_accesses =
            detail::build_cache_event(detail::NODE, detail::PREFETCH, detail::ACCESS),
        node_prefetch_misses =
            detail::build_cache_event(detail::NODE, detail::PREFETCH, detail::MISS),
    };

    enum class HardwareEventConfig : uint64_t
    {
        cpu_cycles = PERF_COUNT_HW_CPU_CYCLES,
        instructions = PERF_COUNT_HW_INSTRUCTIONS,
        cache_references = PERF_COUNT_HW_CACHE_REFERENCES,
        cache_misses = PERF_COUNT_HW_CACHE_MISSES,
        branch_instructions = PERF_COUNT_HW_BRANCH_INSTRUCTIONS,
        branch_misses = PERF_COUNT_HW_BRANCH_MISSES,
        bus_cycles = PERF_COUNT_HW_BUS_CYCLES,
        stalled_cycles_frontend = PERF_COUNT_HW_STALLED_CYCLES_FRONTEND,
        stalled_cycles_backend = PERF_COUNT_HW_STALLED_CYCLES_BACKEND,
        ref_cpu_cycles = PERF_COUNT_HW_REF_CPU_CYCLES,
    };

    enum class HardwareEventFlag : uint64_t
    {
        exclude_user,
        exclude_kernel,
        exclude_hypervisor,
        exclude_host,
        exclude_guest,
        exclude_callchaing_kernel,
        exclude_callchain_user
    };

    template <typename T>
    concept HardwareEventConfigConcept = std::same_as<std::remove_cvref_t<T>, HardwareEventConfig>;

    template <typename T>
    concept HardwareCacheEventConfigConcept =
        std::same_as<std::remove_cvref_t<T>, HardwareCacheEventConfig>;

    template <typename T>
    concept EventConfig = HardwareEventConfigConcept<T> || HardwareCacheEventConfigConcept<T>;

    class HardwareCountedEventBuilder
    {
        public:
            [[nodiscard]]
            explicit constexpr HardwareCountedEventBuilder(EventConfig auto config) noexcept
            {
                m_event.config = std::to_underlying(config);
                m_event.size = sizeof(m_event);

                using T = decltype(config);

                if constexpr (HardwareEventConfigConcept<T>)
                {
                    m_event.type = PERF_TYPE_HARDWARE;
                }
                else if constexpr (HardwareCacheEventConfigConcept<T>)
                {
                    m_event.type = PERF_TYPE_HW_CACHE;
                };
            };

            constexpr HardwareCountedEventBuilder &add_flag(HardwareEventFlag flag) noexcept
            {
                set_flag(flag, true);

                return *this;
            };

            constexpr HardwareCountedEventBuilder &remove_flag(HardwareEventFlag flag) noexcept
            {
                set_flag(flag, false);

                return *this;
            };

            [[nodiscard]]
            constexpr HardwareCountedEvent get() noexcept
            {
                return HardwareCountedEvent{m_event};
            };

        private:
            perf_event_attr m_event{};

            constexpr void set_flag(HardwareEventFlag flag, bool value)
            {
                switch (flag)
                {
                    case HardwareEventFlag::exclude_user:
                    {
                        m_event.exclude_user = value;
                        break;
                    }
                    case HardwareEventFlag::exclude_kernel:
                    {
                        m_event.exclude_kernel = value;
                        break;
                    }
                    case HardwareEventFlag::exclude_hypervisor:
                    {
                        m_event.exclude_hv = value;
                        break;
                    }
                    case HardwareEventFlag::exclude_host:
                    {
                        m_event.exclude_host = value;
                        break;
                    }
                    case HardwareEventFlag::exclude_guest:
                    {
                        m_event.exclude_guest = value;
                        break;
                    }
                    case HardwareEventFlag::exclude_callchaing_kernel:
                    {
                        m_event.exclude_callchain_kernel = value;
                        break;
                    }
                    case HardwareEventFlag::exclude_callchain_user:
                    {
                        m_event.exclude_callchain_user = value;
                        break;
                    };
                };
            };
    };

    static_assert(
        []()
        {
            [[maybe_unused]] HardwareCountedEventBuilder e{HardwareEventConfig::cpu_cycles};

            return true;
        }());
}; // namespace hardware
