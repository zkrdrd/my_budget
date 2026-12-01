#include <iostream>
#include <print>
#include <base_vallet.hpp>
#include <typeinfo>


int main()
{
    int menu;
    float value;
    float balance;
    BaseVallet vallet;
    do {
        std::println("1. Новый кошелек.");
        std::println("2. Посмотреть баланс.");
        std::println("3. Добавить денег.");
        std::println("4. Убавить денег.");
        std::println("5. Посмотреть транзакции.");
        std::println("0. выход.");
        std::cin >> menu;

        switch (menu)
        {
        case 1:
            vallet = BaseVallet();
            std::println("Кошелек создан");
            break;
        case 2:
            balance = vallet.get_balance();
            std::println("Баланс: {}", balance);
            break;
        case 3:
            std::println("Сколько добавить?");
            std::cin >> value;
            std::println("{}", typeid(value).name());
            vallet.add_balance( value );
            std::println("Добавлено: {}", value);
            break;
        case 4:
            std::println("Сколько убавить?");
            std::cin >> value;
            vallet.minus_balance( value );
            std::println("Убавлено: {}", value);
            break;
        case 5:
            vallet.print_transactions();
            break;
        default:
            break;
        }
    }
    while ( menu );
    
    return 0;
}