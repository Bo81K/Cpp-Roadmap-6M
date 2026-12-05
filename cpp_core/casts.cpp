#include <iostream>
#include <memory>
#include <vector>

class Animal {
public:
    virtual ~Animal() = default;
    virtual void speak() const {
        std::cout << "Some animal sound\n";
    }
};

class Dog : public Animal {
public:
    void speak() const override {
        std::cout << "Woof!\n";
    }
    void fetch() const {
        std::cout << "Fetching the ball!\n";
    }
};

class Cat : public Animal {
public:
    void speak() const override {
        std::cout << "Meow!\n";
    }
    void climb() const {
        std::cout << "Climbing the tree!\n";
    }
};

int main() {
    std::cout << "1. Преобразование числовых типов\n";

    int x = 42;
    double y = static_cast<double>(x);  //int -> double

    double pi = 3.14159;
    int truncated = static_cast<int>(pi);  //double -> int (отсекаем дробную часть)

    std::cout << "x = " << x << " y = " << y << "\n";
    std::cout << "pi = " << pi << " truncated = " << truncated << "\n";

    std::cout << "1. Преобразование вверх по иерархии (upcasting)\n";

    Dog dog;
    Animal* animal_ptr = static_cast<Animal*>(&dog);  //Dog* → Animal*
    animal_ptr->speak();  // Вызовет Dog::speak() (виртуальная функция)

    std::cout << "3. Преобразование вниз по иерархии (downcasting) БЕЗ проверки\n";

    Animal* base_ptr = &dog;
    Dog* dog_ptr = static_cast<Dog*>(base_ptr);  // Animal* → Dog* (ОПАСНО без проверки)
    dog_ptr->fetch();  // Работает, потому что на самом деле это Dog

    // Но если бы base_ptr указывал на Cat:
    // Cat cat;
    // Animal* another_ptr = &cat;
    // Dog* wrong_ptr = static_cast<Dog*>(another_ptr);  // UB! Это Cat, а не Dog

    std::cout << "4. Безопасное преобразование вниз (dynamic_cast)\n";

    std::vector<std::unique_ptr<Animal>> zoo;
    zoo.push_back(std::make_unique<Dog>());
    zoo.push_back(std::make_unique<Cat>());
    zoo.push_back(std::make_unique<Dog>());

    for (const auto& animal : zoo) {
        animal->speak();  //виртуальный вызов который сработает для всех

        if (Dog* dog = dynamic_cast<Dog*>(animal.get())) {
            dog->fetch();
        }

        if (Cat* cat = dynamic_cast<Cat*>(animal.get())) {
            cat->climb();
        }

        std::cout << "\n";
    }

    std::cout << "\n 5. const_cast\n";
    const int const_value = 42;
    // int* mutable_ptr = &const_value; // ошибка компиляции

    int* mutable_ptr = const_cast<int*>(&const_value);  //убрали конст
    std::cout << "const_value = " << const_value << "\n";
    std::cout << "mutable_ptr points to: " << *mutable_ptr << "\n";

    // вызов функции, которая не принимает const, но не изменяет
    void legacyFunction(char* str);  // пример - старая C-функция
    const char* message = "Hello";
    // legacyFunction(const_cast<char*>(message));  // так можно, если функция не меняет строку

    std::cout << " 6. reinterpret_cast - побитовое переосмысление\n";
    int value = 0x12345678;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);

    std::cout << "Value as bytes: ";

    for (size_t i = 0; i < sizeof(int); ++i) {
        std::cout << std::hex << static_cast<int>(bytes[i]) << " ";
    }
    std::cout << std::dec << "\n";
    // reinterpret_cast можно использовать только для очень специфичных задач
    // например работа с сырыми данными, сериализация, взаимодействие с C-библиотеками
    return 0;
}
