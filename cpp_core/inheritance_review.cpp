#include <iostream>
#include <memory>
#include <vector>

class Animal {
public:
    // TODO 1: сделай деструктор виртуальным
    virtual ~Animal() {
        std::cout << "~Animal\n";
    }

    virtual void speak() const {
        std::cout << "Some sound\n";
    }
};

// TODO 2: добавь нужное ключевое слово, чтобы наследование было публичным
class Dog : public Animal {
public:
    ~Dog() {
        std::cout << "~Dog\n";
    }
    void speak() const override {
        std::cout << "Woof!\n";
    }
};

int main() {
    std::cout << "=== 1. Апкастинг ===\n";
    Dog dog;
    Animal* a = &dog;
    a->speak();

    std::cout << "\n=== 2. Полиморфное удаление ===\n";
    std::unique_ptr<Animal> ptr = std::make_unique<Dog>();
    ptr->speak();

    std::cout << "\n=== Конец main ===\n";
    return 0;
}
