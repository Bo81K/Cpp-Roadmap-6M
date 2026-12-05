#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    int multiplier = 10;
    
    std::cout << " 1. Захват по значению [x] \n";
    
    // TODO 1: Напиши лямбду, которая захватывает multiplier ПО ЗНАЧЕНИЮ
    // и печатает "number * multiplier = результат"
    std::for_each(numbers.begin(), numbers.end(), [multiplier](int n){
        std::cout << n * multiplier << "\n";
    });
    
    std::cout << "multiplier after: " << multiplier << "\n";
    
    std::cout << "\n 2. Захват по ссылке [&x] \n";
    
    int sum = 0;
    // TODO 2: Напиши лямбду, которая захватывает sum ПО ССЫЛКЕ
    // и прибавляет к sum каждый элемент
    std::for_each(numbers.begin(), numbers.end(), [&sum](int n) {
        sum += n;
    });
    
    std::cout << "sum = " << sum << "\n";
    
    std::cout << "\n 3. Mutable лямбда \n";
    
    int counter = 0;
    // TODO 3: Напиши лямбду, которая захватывает counter ПО ЗНАЧЕНИЮ
    // и ИНКРЕМЕНТИРУЕТ его внутри (потребуется mutable!)
    auto countCalls = [counter]() mutable {
        counter++;
        std::cout << "counter inside lambda = " << counter << "\n";
    };
    
    countCalls();
    countCalls();
    countCalls();
    
    std::cout << "counter outside = " << counter << "\n";  // должно быть 0
    
    std::cout << "\n 4. Практика: std::sort с лямбдой \n";
    
    struct Person {
        std::string name;
        int age;
    };
    
    std::vector<Person> people = {
        {"Alice", 30},
        {"Bob", 25},
        {"Charlie", 35}
    };
    
    // TODO 4: Отсортируй people по возрасту (по убыванию)
    std::sort(people.begin(), people.end(),[](Person& a, Person& b ){
        return a.age > b.age;
    });
    
    for (const auto& p : people) {
        std::cout << p.name << ": " << p.age << "\n";
    }
    
    return 0;
}