#include <iostream>

#include "priority.h"

int main() {
    using taskmanager::Priority;

    Priority p1 = Priority::Low;
    Priority p2 = Priority::Medium;
    Priority p3 = Priority::High;
    Priority p4 = Priority::Critical;

    std::cout << p1 << " " << p2 << " " << p3 << " " << p4 << "\n";

    std::cout << "Low < Critical: " << (p1 < p4) << "\n";

    // благодаря enum class не происходит неявного преобразования в int
    // int x = Priority::High;

    return 0;
}
