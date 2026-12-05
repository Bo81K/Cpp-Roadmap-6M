#include <cmath>
#include <iostream>
#include <string>

/* Без namespace получаем ошибку
class Logger {
public:
    void log(const std::string& msg) {
        std::cout << "Log: " << msg << "\n";
    }
};

class Logger {  // переопределение класса
public:
    void log(const std::string& msg) {
        std::cerr << "Error: " << msg << "\n";
    }
};
*/

// Решение через namespaces
namespace MyApp {
    class Logger {
    public:
        void log(const std::string& msg) {
            std::cout << "[MyApp] " << msg << "\n";
        }
    };

    void printMessage() {
        std::cout << "Hello from MyApp!\n";
    }
}  // namespace MyApp

namespace ThirdParty {
    class Logger {
    public:
        void log(const std::string& msg) {
            std::cout << "[ThirdParty] " << msg << "\n";
        }
    };

    void printMessage() {
        std::cout << "Hello from ThirdParty!\n";
    }
}  // namespace ThirdParty

// Старый способ (до C++17)
namespace Company {
    namespace Department {
        namespace Team {
            void doWork() {
                std::cout << "Working in Company::Department::Team\n";
            }
        }  // namespace Team
    }  // namespace Department
}  // namespace Company

// Новый способ (C++17)
namespace Company2::Department2::Team2 {
    void doWork() {
        std::cout << "Working in Company2::Department2::Team2\n";
    }
}  // namespace Company2::Department2::Team2

namespace Geometry {
    struct Point {
        double x, y;
    };

    double distance(const Point& p) {
        return std::sqrt(p.x * p.x + p.y * p.y);
    }

    //перегрузка оператора <<
    std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }
}  // namespace Geometry

// friend функции
class BankAccount {
private:
    std::string owner_;
    double balance_;

public:
    BankAccount(const std::string& owner, double balance) : owner_(owner), balance_(balance) {}

    friend void printBalance(const BankAccount& account);

    // friend оператор <<
    friend std::ostream& operator<<(std::ostream& os, const BankAccount& acc);

    // Обычный метод
    void deposit(double amount) {
        balance_ += amount;
    }
};

void printBalance(const BankAccount& account) {
    // Можем обращаться к приватным полям!
    std::cout << "Owner: " << account.owner_ << ", Balance: $" << account.balance_ << "\n";
}

std::ostream& operator<<(std::ostream& os, const BankAccount& acc) {
    os << "[" << acc.owner_ << ": $" << acc.balance_ << "]";
    return os;
}

class User;  // Forward declaration

class UserManager {
public:
    void printUserInfo(const User& user);
    void changeUserPassword(User& user, const std::string& newPass);
};

class User {
private:
    std::string username_;
    std::string password_;
    int loginAttempts_;

public:
    User(const std::string& username, const std::string& password)
        : username_(username), password_(password), loginAttempts_(0) {}

    // UserManager имеет доступ ко ВСЕМ приватным полям User
    friend class UserManager;

    // Обычный пользователь не должен иметь доступ к password_
    void printPublicInfo() const {
        std::cout << "Username: " << username_ << "\n";
        // std::cout << "Password: " << password_ << "\n";//Не для пользователя
    }
};

void UserManager::printUserInfo(const User& user) {
    // Имеем доступ к приватным полям User
    std::cout << "Admin View\n";
    std::cout << "Username: " << user.username_ << "\n";
    std::cout << "Password: " << user.password_ << "\n";
    std::cout << "Login attempts: " << user.loginAttempts_ << "\n";
}

void UserManager::changeUserPassword(User& user, const std::string& newPass) {
    std::cout << "Changing password for " << user.username_ << "\n";
    user.password_ = newPass;  // Прямой доступ к приватному полю
    user.loginAttempts_ = 0;
}

int main() {
    std::cout << "1. Использование namespaces\n";

    // Полная квалификация
    MyApp::Logger logger1;
    ThirdParty::Logger logger2;

    logger1.log("Message from MyApp");
    logger2.log("Message from ThirdParty");

    MyApp::printMessage();
    ThirdParty::printMessage();

    std::cout << "2. using declarations\n";
    // using declaration - используем конкретное имя без квалификации
    using MyApp::Logger;

    Logger logger3;  // Теперь это MyApp::Logger
    logger3.log("Using declaretion works!");

    // using namespace - используем ВСЁ из namespace (ОПАСНО!)
    {
        using namespace ThirdParty;
        printMessage();  // ThirdParty::printMessage()

        // ⚠️ Теперь Logger конфликтует с MyApp::Logger!
        // Logger logger4;  // ❌ Ошибка: неоднозначность
    }

    // Вне блока using namespace уже не действует
    // printMessage();  // ❌ Ошибка: printMessage не найдено

    std::cout << "3. Nested namespaces\n";

    Company::Department::Team::doWork();
    Company2::Department2::Team2::doWork();

    // using для упрощения
    namespace MyTeam = Company::Department::Team;  // Namespace alias
    MyTeam::doWork();

    std::cout << "4. ADL (Argument-Dependent Lookup)\n";

    Geometry::Point p{3.0, 4.0};

    // distance находится автоматически через ADL!
    // Компилятор видит, что аргумент — Geometry::Point,
    // и ищет функцию distance в namespace Geometry
    std::cout << "Distance: " << distance(p) << "\n";

    // То же самое с оператором <<
    std::cout << "Point: " << p << "\n";  // Работает без Geometry::

    std::cout << "5. friend функции\n";

    BankAccount account("Alice", 1000.0);

    // friend функция имеет доступ к приватным полям
    printBalance(account);

    // friend оператор <<
    std::cout << "Account: " << account << "\n";

    account.deposit(500.0);
    std::cout << "After deposit: " << account << "\n";

    std::cout << "6. friend класс\n";

    User user("bob", "secret123");
    UserManager manager;

    user.printPublicInfo();  // Публичная информация

    manager.printUserInfo(user);  // Админ видит всё (friend класс)
    manager.changeUserPassword(user, "newpass456");
    manager.printUserInfo(user);

    return 0;
}
