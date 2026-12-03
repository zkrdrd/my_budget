#include <iostream>
#include <print>
#include <base_vallet.hpp>
#include <typeinfo>
#include <string>

int main()
{
    int menu = -1;
    int transaction = -1;
    float value;
    std::optional< BaseVallet > base_vallet;

    std::string name;
    std::string description;


    do {
        std::println( "1. Создать счет." );
        std::println( "2. Посмотреть список счетов." );
        std::println( "2. Посмотреть баланс." );
        std::println( "3. Добавить денег." );
        std::println( "4. Убавить денег." );
        std::println( "5. Посмотреть транзакции." );
        std::println( "0. Выход." );
        std::cin >> menu;

        switch (menu)
        {
        case 1:
            std::println( "Название счета." );
            std::getline( std::cin >> std::ws, name );
            std::println( "Описание счета." );
            std::getline( std::cin >> std::ws, description );
            base_vallet = BaseVallet( name, description );
            std::println( "Счет создан счета.\n" );
            break;
        case 2:
            base_vallet.value().vallets_list();
            break;
        // case 2:
        //     std::println( "Баланс: {}", vallet.get_balance() );
        //     break;
        // case 3:
        //     std::println( "Сколько добавить?" );
        //     std::cin >> value;
        //     vallet.add_balance( value );
        //     std::println( "Текущий баланс: {}\n", vallet.get_balance() );
        //     break;
        // case 4:
        //     std::println( "Сколько убавить?" );
        //     std::cin >> value;
        //     vallet.minus_balance( value );
        //     std::println( "Текущий баланс: {}\n", vallet.get_balance() );
        //     break;
        // case 5:
        //     do{
        //         vallet.print_transactions();
        //         std::println( "\nВыберите элемент который раскрыть, вернуться назад 0: " );
        //         std::cin >> transaction;
        //         vallet.print_tansaction( transaction );
        //     } while ( transaction );
        //     break;
        default:
            break;
        }
    }
    while ( menu );
    
    return 0;
}