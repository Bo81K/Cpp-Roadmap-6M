#pragma once

#include <cstdint>
#include <ostream>

namespace taskmanager {
    enum class Priority : std::uint8_t {
        Low = 0,
        Medium = 1,
        High = 2,
        Critical = 3
    };

    inline const char* toString(Priority p) {
        switch (p) {
            case Priority::Low: return "Low";
            case Priority::Medium: return "Medium";
            case Priority::High: return "High";
            case Priority::Critical: return "Critical";
        }
        return "Unknown type";
    }

    inline std::ostream& operator<<(std::ostream& os, Priority p) {
        return os << toString(p);
    }
}  // namespace taskmanager
