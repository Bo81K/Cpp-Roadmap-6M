#include <iostream>
#include <memory>
#include <vector>

class Animal {
public:
    virtual ~Animal() = default;
    virtual void speak() const {
        std::cout << "Some sound\n";
    }
};

class Dog : public Animal {
public:
    void speak() const override {
        std::cout << "Woof!\n";
    }
    void fetch() const {
        std::cout << "Fetching!\n";
    }
};

class Cat : public Animal {
public:
    void speak() const override {
        std::cout << "Meaw!\n";
    }
    void climb() const {
        std::cout << "Climbimg!\n";
    }
};

int main() {
    double x = 5.2;
    int y = static_cast<int>(x);

    std::cout << y << "\n";

    Dog dog;
    Cat cat;

    Animal* animal_ptr = static_cast<Animal*>(&dog);
    animal_ptr->speak();

    std::vector<std::unique_ptr<Animal>> zoo;
    zoo.push_back(std::make_unique<Dog>());
    zoo.push_back(std::make_unique<Cat>());

    for (const auto& animal : zoo) {
        Dog* dog_ptr = dynamic_cast<Dog*>(animal.get());
        if (dog_ptr) {
            dog_ptr->fetch();
        }
    }

    const int const_value = 100;

    int* mutable_ptr = const_cast<int*>(&const_value);
    std::cout << "const_value = " << const_value << "\n";
    std::cout << "mutable_ptr points to: " << *mutable_ptr << "\n";

    int value = 0x12345678;

    unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);

    std::cout << "Value as bytes: ";
    for (size_t i = 0; i < sizeof(int); ++i) {
        std::cout << std::hex << static_cast<int>(bytes[i]) << " ";
    }
    std::cout << std::dec << "\n";
    std::cout << "(Little-endian)\n";
}
