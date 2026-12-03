#include <iostream>
#include <print>
#include <base_vallet.hpp>
#include <typeinfo>


int main()
{
    int menu = -1;
    int transaction = -1;
    float value;
    BaseVallet vallet = BaseVallet();
    do {
        std::println( "1. Посмотреть баланс." );
        std::println( "2. Добавить денег." );
        std::println( "3. Убавить денег." );
        std::println( "4. Посмотреть транзакции." );
        std::println( "0. Выход." );
        std::cin >> menu;

        switch (menu)
        {
        case 1:
            std::println( "Баланс: {}", vallet.get_balance() );
            break;
        case 2:
            std::println( "Сколько добавить?" );
            std::cin >> value;
            vallet.add_balance( value );
            std::println( "Текущий баланс: {}\n", vallet.get_balance() );
            break;
        case 3:
            std::println( "Сколько убавить?" );
            std::cin >> value;
            vallet.minus_balance( value );
            std::println( "Текущий баланс: {}\n", vallet.get_balance() );
            break;
        case 4:
            do{
                vallet.print_transactions();
                std::println( "\nВыберите элемент который раскрыть, вернуться назад 0: " );
                std::cin >> transaction;
                vallet.print_tansaction( transaction );
            } while ( transaction );
            break;
        default:
            break;
        }
    }
    while ( menu );
    
    return 0;
}