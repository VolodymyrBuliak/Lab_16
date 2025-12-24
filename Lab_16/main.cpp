#include <iostream>
#include <memory>
#include <string>
#include <limits> 
#include "Capacitor.h"
#include "Nodes.h"

#ifdef _WIN32
#include <windows.h> 
#endif

using namespace std;

shared_ptr<Capacitor> inputCapacitor() {
    double cap, volt;
    string mat;

    cout << "\n--- Введення параметрів конденсатора ---\n";
    cout << "Введіть ємність (мкФ): ";
    while (!(cin >> cap)) { 
        cout << "Помилка! Введіть числове значення: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Введіть напругу (В): ";
    while (!(cin >> volt)) {
        cout << "Помилка! Введіть числове значення: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Введіть тип матеріалу: ";
    cin >> mat; 

    return make_shared<Capacitor>(cap, volt, mat);
}

void menuUniquePtr() {
    cout << "\n[Завдання 2: Робота з std::unique_ptr]\n";
    cout << "Створення унікального вказівника...\n";

    double c, v; string m;
    cout << "Ємність: "; cin >> c;
    cout << "Напруга: "; cin >> v;
    cout << "Матеріал: "; cin >> m;

    unique_ptr<Capacitor> item1 = make_unique<Capacitor>(c, v, m);

    cout << "\nСпроба копіювання (item2 = item1) заборонена компілятором.\n";
    cout << "Виконуємо переміщення права власності (std::move)...\n";
    
    unique_ptr<Capacitor> item2 = move(item1);

    if (!item1) cout << "item1 тепер порожній (nullptr).\n";
    if (item2) {
        cout << "item2 тепер володіє об'єктом: ";
        item2->printInfo();
    }
    cout << "Завершення функції (item2 буде знищено автоматично)...\n";
}

void menuSharedPtr() {
    cout << "\n[Завдання 3: Робота з std::shared_ptr]\n";
    cout << "Створіть спільний об'єкт:\n";
    
    auto shared1 = inputCapacitor(); 

    cout << "Кількість посилань (use_count): " << shared1.use_count() << "\n";
    
    cout << "Створення копії вказівника (shared2 = shared1)...\n";
    auto shared2 = shared1;
    cout << "Кількість посилань: " << shared1.use_count() << "\n";

    {
        cout << "--- Вхід у внутрішній блок коду ---\n";
        auto shared3 = shared1; 
        cout << "Кількість посилань всередині блоку: " << shared1.use_count() << "\n";
        cout << "--- Вихід з блоку ---\n";
    }
    cout << "Кількість посилань після виходу з блоку: " << shared1.use_count() << "\n";
}

void menuLinkedList() {
    cout << "\n[Завдання 5: Двозв'язний список]\n";
    
    cout << "Введіть дані для 1-го вузла списку:";
    auto data1 = inputCapacitor();
    auto node1 = make_shared<ListNode>(data1);

    cout << "Введіть дані для 2-го вузла списку:";
    auto data2 = inputCapacitor();
    auto node2 = make_shared<ListNode>(data2);

    node1->next = node2;
    node2->prev = node1;

    cout << "\nПеревірка навігації по списку:\n";
    cout << "Елемент 1 вказує вперед (next) на -> "; 
    if(node1->next) node1->next->data->printInfo();

    cout << "Елемент 2 вказує назад (prev) на -> ";
    if(auto locked = node2->prev.lock()) {
        locked->data->printInfo();
    } else {
        cout << "Об'єкт вже видалено.\n";
    }
}

int main() {
    #ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    #endif

    int choice;
    do {
        cout << "\n================ МЕНЮ ================\n";
        cout << "1. Тест std::unique_ptr (Унікальний вказівник)\n";
        cout << "2. Тест std::shared_ptr (Спільний вказівник)\n";
        cout << "3. Тест std::weak_ptr (Циклічні посилання)\n";
        cout << "4. Імітація двозв'язного списку (List)\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";

        while (!(cin >> choice)) {
            cout << "Будь ласка, введіть число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                menuUniquePtr();
                break;
            case 2:
                menuSharedPtr();
                break;
            case 3:
                {
                    cout << "\n[Завдання 4: Перевірка циклічних посилань]\n";
                    auto a = make_shared<ChildA>();
                    auto b = make_shared<ChildB>();
                    a->ptrB = b;
                    b->ptrA = a;
                    cout << "Цикл створено.\n";
                    cout << "При виході з блоку пам'ять повинна звільнитися коректно.\n";
                }
                break;
            case 4:
                menuLinkedList();
                break;
            case 0:
                cout << "Завершення роботи програми.\n";
                break;
            default:
                cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    return 0;
}