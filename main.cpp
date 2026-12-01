#include "perfer/HardwareCountedEventBuilder.hpp"
#include "perfer/HardwareCountedEventConfig.hpp"
#include "perfer/HardwareCountedEventRunner.hpp"
#include <linux/perf_event.h>

int main()
{
    constexpr auto event{
        hardware::HardwareCountedEventBuilder{hardware::HardwareCacheEventConfig::l1d_read_accesses}
            .add_flag(hardware::HardwareEventFlag::exclude_kernel)
            .get()};

    auto config{hardware::HardwareCountedEventConfig{}};
    config.add_flag(hardware::HardwareCountedEventConfigFlags::exclusive);
    config.add_flag(hardware::HardwareCountedEventConfigFlags::pinned);
    config.add_flag(hardware::HardwareCountedEventConfigFlags::disabled);

    auto runner{hardware::HardwareCountedEventRunner{{event}, config, 0, -1}};

    runner.start();

    runner.stop();

    const auto result{runner.get_result()};

    std::cout << "event result: " << result.get_at(0);
};
