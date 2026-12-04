#pragma once

#include <asm-generic/errno.h>
#include <cerrno>
#include <concepts>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <linux/perf_event.h>
#include <linux/version.h>
#include <ostream>
#include <string>
#include <sys/syscall.h>
#include <sys/types.h>
#include <tuple>
#include <unistd.h>

namespace perfer::internal
{

    template <typename T>
    concept coutable = requires(std::iostream &os, const T &t) {
        { os << t } -> std::same_as<std::ostream &>;
    };

    template <coutable... T> inline void DCOUT(T &&...params)
    {
#ifndef NDEBUG

        ((std::cout << std::forward<decltype(params)>(params)), ...);

        std::cout << std::endl;

#endif
    };
    /*
     * peo stands for perf_event_open
     */
    [[nodiscard]]
    constexpr std::string get_peo_err_cause(int err, [[maybe_unused]] perf_event_attr before,
                                            perf_event_attr *after) noexcept
    {
        std::string result{};

        if (err == E2BIG)
        {
            const auto size_expected_by_kernel{after->size};
            result = "perf_event_attr.size was too small/big, kernel expected size: " +
                     std::to_string(size_expected_by_kernel) + "\n";
        }
        else if (err == EACCES)
        {
            result = "Access denied, you may need more permissive perf_event_paranoid setting. Try "
                     "using with sudo";
        }
        else if (err == EBADF)
        {
            result = "group_fd file descriptor is not valid, if PERF_FLAG_PID_CGROUP was set, the "
                     "cgroup fd in pid is not valid";
        }
        else if (err == EBUSY)
        {
            result = "Another event already has exclusive access to the PMU";
        }
        else if (err == EFAULT)
        {
            result = "attr pointer points at an invalid memory address";
        }
        else if (err == EINTR)
        {
            result = "Tried to mix perf and ftrace handling for uprobe";
        }
        else if (err == EINVAL)
        {
            result = "Specified event is invalid";
        }
        else if (err == EMFILE)
        {
            result = "Large number of events opened, the per process limit on open file "
                     "descriptors was maybe reached";
        }
        else if (err == ENODEV)
        {
            result = "Event involves a feature not supported by the current cpu";
        }
        else if (err == ENOENT)
        {
            result = "type setting is not valid. Also this error could be returned for some "
                     "unsupported generic event";
        }
        else if (err == ENOSPC)
        {
#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 3, 0)
            result = "Not enough room for the event";

#else

            result = "More breakpoint events that supported by hardware";

#endif
        }
        else if (err == ENOSYS)
        {
            result = "PERF_SAMPLE_STACK_USER is set in sample_type, but it is not supported by the "
                     "hardware";
        }
        else if (err == EOPNOTSUPP)
        {
            result = "Event not supported by the hardware";
        }
        else if (err == EOVERFLOW)
        {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 8, 0)
            result = "PERF_SAMPLE_CALLCHAIN was requested but sample_max_stack was larger tha "
                     "maximum in /proc/sys/kernel/perf_event_max_stack";
#else
            result = "Unknown error";
#endif
        }
        else if (err == EPERM)
        {
            result =
                "Unsupported exclude_hv, exclude_idle, exclude_user, exclude_kernel was specified.";

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 8, 0)
            result += "\nAlso this event may need CAP_PERFMON capatability";
#else

            result += "\nThis event may also need CAP_SYS_ADMIN permissions or a more permissive "
                      "perf_event_paranoid setting";

#endif

            result += "\nCould happen also because the breakpoint was set on the kernel address";

#if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 13, 0)
            result += "\nCould also happen because kernel function-trace tracepoint was set";
#endif
        }
        else if (err == ESRCH)
        {
            result = "Attempted to attach to a process that does not exist";
        }
        else
        {
            result = "Unknown error";
        };

        return result;
    };

    [[nodiscard]]
    constexpr std::string get_ioctl_err_cause(int err) noexcept;

    [[nodiscard]]
    constexpr std::string get_pid_cpu_desc(pid_t pid, int cpu) noexcept;

    [[nodiscard]]
    inline long perf_event_open(perf_event_attr *attr, pid_t pid, int cpu, int group_fd,
                                unsigned long flags)
    {
        return syscall(SYS_perf_event_open, attr, pid, cpu, group_fd, flags);
    };

    [[nodiscard]]
    constexpr uint64_t combine_cache_event(perf_hw_cache_id cache_id, perf_hw_cache_op_id op_id,
                                           perf_hw_cache_op_result_id op_result_id) noexcept
    {
        return ((static_cast<uint64_t>(cache_id)) |
                (static_cast<uint64_t>(op_id) << static_cast<uint64_t>(8)) |
                (static_cast<uint64_t>(op_result_id) << static_cast<uint64_t>(16)));
    }

    [[nodiscard]]
    constexpr std::string get_close_err_cause(int err) noexcept
    {
        const std::string nfs_err{
            "On NFS, this error are not reported until subsequent write(), fsync() or close()"};

        switch (err)
        {
            case EBADF:
                return "Invalid file descriptor";
            case EINTR:
                return "close() was interrupted by a signal";
            case EIO:
                return "I/O error occured";
            case ENOSPC:
                return nfs_err;
            case EDQUOT:
                return nfs_err;

            default:
                return "Unknown open() error";
        };
    };

    [[nodiscard]]
    constexpr std::string get_read_err_cause(int err)
    {
        switch (err)
        {
            case EAGAIN:
                return "EAGAIN or EWOULDBLOCK";
            case EBADF:
                return "EBADF";
            case EFAULT:
                return "EFAULT";
            case EINTR:
                return "EINTR";
            case EINVAL:
                return "EINVAL";
        }
    };

} // namespace perfer::internal
