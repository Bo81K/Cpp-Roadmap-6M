#include <iostream>
#include <array>
#include <cstdint>

// Функция, которая может вычисляться на этапе компиляции
constexpr int factorial(int n) {
    // До C++ можно было использовать только return и никаких циклов
    // Начиная с C++ 14 можно использовать циклы, if, и т.д.

    int result = 1;
    for (int i = 2; i <= n; ++i){
        result *= i;
    }

    return result;
}


// Рекурсивная версия (работает даже в C++11)
constexpr int factorial_recursive(int n) {
    return (n <= 1) ? 1 : n * factorial_recursive(n - 1);
}


template<int N>
struct Factorial
{
    static constexpr int value = N * Factorial <N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};
 //но такой пример плох, т.к. инстанцирование шаблонов грузит компилятор
    // также у компилятора есть ограничение рекурсии например у GCC по умолчанию 900
//Современный способ (constexpr функции, с С++14 и далее):
// constexpr int factorial(int n) {
//     int result = 1;
//     for (int i = 2; i <= n; ++i) {
//         result *= i;
//     }
//     return result;
// }

// FNV-1a хеш алгоритм
constexpr uint32_t fnv1a_hash(const char* str, size_t length) {
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < length; ++i) {
        hash ^= static_cast <uint32_t>(str[i]);
        hash *= 16777619u;
    }
    return hash;
}
int main() {
    std::cout << "1. constexpr переменные\n";
    // Обычная константа — значение известно во время выполнения
    const int runtime_const = 42;

    // constexpr — значение известно на этапе компиляции
    constexpr int compile_time_const = 42;
    
    // Разница: constexpr можно использовать там,
    // где нужна константа времени компиляции
    
    //пример использования
    /*
    int s3 = 10;
    int arr4[s3];                    // ❌ VLA (не константа)

    const int s4 = get_value();      // Значение при выполнении
    int arr5[s4];                    // ❌ VLA (const, но runtime)

    int n;
    std::cin >> n;
    int arr6[n];                     // ❌ VLA (runtime)
    
    данный примеры VLA (Variable Length Arrays) - размер определяется во время выполнения
    Так писать можно только в C, но не в C++
    Чтобы написать подобное в C++ используется следующее:*/
    int arr1[10];                    // ✅ Фиксированный размер (литерал)

    constexpr int s1 = 10;
    int arr2[s1];                    // ✅ Фиксированный размер (constexpr)

    const int s2 = 10;
    int arr3[s2];                    // ✅ Фиксированный размер (const + литерал)

    // Или используют в шаблонах:
    std::array<int, compile_time_const> my_array;  // ✅ Работает
    // std::array<int, runtime_const> my_array2;  // ❌ Не всегда работает
    
    std::cout << "compile_time_const = " << compile_time_const << "\n";
    std::cout << "Array size: " << my_array.size() << "\n";

    std::cout << "2. constexpr функции\n";
    // всё выисляется на этапе компиляции
    constexpr int fact5 = factorial(5);
    constexpr int fact10 = factorial_recursive(10);

    std::cout << "5! = " << fact5 << "\n";
    std::cout << "10! = " << fact10 << "\n";

    //но также функцию можно вызвать и во время выполнения!!!

    int n;
    std::cout << "Введите число: ";
    std::cin >> n;
    // вычислится при выполнении
    int runtime_fact = factorial(n);
    std::cout << n << "! = " << runtime_fact << "\n";


    std::cout << "3. constexpr и массивы\n";

    constexpr int size = factorial(5);

    int big_array[size];

    std::cout << "Array size: " << size << "\n";
    std::cout << "Array size in bytes: " << sizeof(big_array) << "\n";


    /*Начиная с C++17, лямбды автоматически становятся constexpr,
    если все операции внутри могут быть выполнены при компиляции:
    // C++17: автоматически constexpr
    constexpr int x = []() { return 42; }();

    // До C++17: нужно явно указать
    constexpr int x = []() constexpr { return 42; }();
    */

    // заполнение массива на этапе компиляции
    constexpr std::array<int, 5> squares = []() {
        std::array<int, 5> arr{};
        for (int i = 0; i < 5; ++i) {
            arr[i] = i*i;
        }
        return arr;
    }(); // Немедленно вызываемая лямбда (IIFE - Immediately Invoked Function Expression)

    std::cout << "Squares: ";
    for (int sq : squares) {
        std::cout << sq << " ";
    }
    std::cout << "\n";

    //Практические примеры использования IIFE
    /*
    //Конфигурация, зависящая от платформы
    constexpr int buffer_size = []() {
        #ifdef _WIN32
            return 4096;
        #elif defined(__linux__)
            return 8192;
        #else
            return 2048;
        #endif
    }();

    //Инициализация с валидацией
    constexpr int max_connections = []() {
        const int value = 100;
        if (value < 1 || value > 1000) {
            throw std::runtime_error("Invalid value");
        }
        return value;
    }();

    //Создание lookup-таблицы
    // Таблица синусов (360 значений)
    constexpr std::array<double, 360> sin_table = []() {
        std::array<double, 360> table{};
        for (int i = 0; i < 360; ++i) {
            double angle = i * 3.14159265 / 180.0;
            table[i] = std::sin(angle);
        }
        return table;
    }();

    // Используется в runtime без вычислений!
    double get_sin(int degrees) {
        return sin_table[degrees % 360];
    }
    */

    std::cout << "4. constexpr в шаблонах\n";

    
    // вычисляются при компиляции!
    std::cout << "Factorial<5>::value = " << Factorial<5>::value << "\n";
    std::cout << "Factorial<10>::value = " << Factorial<10>::value << "\n";

    //но такой пример плох, т.к. инстанцирование шаблонов грузит компилятор
    // также у компилятора есть ограничение рекурсии например у GCC по умолчанию 900



    constexpr int result = factorial(10);
    std::cout <<"result: " << result << "\n";


    std::cout<< "5. if constexpr (C++17)\n";
    
    // if constexpr — условная компиляция
    // Ветка, которая не выполнится, даже не компилируется!

    auto process = [](auto value) {
        if constexpr (std::is_integral_v<decltype(value)>) {
            std::cout << "Integer: " << value << "\n";
            return value * 2;
        } else if constexpr (std::is_floating_point_v<decltype(value)>) {
            std::cout << "Float: "<< value << "\n";
            return value * 2.0;
        } else {
            std::cout << "Other type\n";
            return value;
        }
    };

    process(42);
    process(4.2);
    process("42 bratuha");

    std::cout << "6. Хеш строки на этпе компиляции\n";

    constexpr uint32_t hello_hash = fnv1a_hash("hello", 5);
    constexpr uint32_t world_hash = fnv1a_hash("world", 5);

    std::cout << "Hash of 'hello': " << hello_hash << "\n";
    std::cout << "Hash of 'world': " << world_hash << "\n";

    // Можно использовать в switch-case!
    constexpr uint32_t command = fnv1a_hash("start", 5);
    
    switch (command) {
        case fnv1a_hash("start", 5):
            std::cout << "Command: START\n";
            break;
        case fnv1a_hash("stop", 4):
            std::cout << "Command: STOP\n";
            break;
        default:
            std::cout << "Unknown command\n";
    }
    return 0;
}