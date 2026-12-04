#include <iostream>
#include <print>
#include <base_vallet.hpp>
#include <typeinfo>
#include <string>
#include <makros.hpp>

auto actions_with_vallet(int vallet, std::optional< BaseVallet > base_vallet ) -> void
{
    int action_vallet = -1;
    int vallet_from = -1;
    int vallet_to = -1;
    float new_balance = 0.0f;
    do {
        auto vallet_card_info = base_vallet.value().vallet_card( vallet );

        std::println( "\n1. Добавить доход." );
        std::println( "2. Добавить расход." );
        std::println( "3. Перевести на счет." );
        std::println( "4. Пополнить со счета." );
        std::println( "0. Назад." );
        std::cin >> action_vallet;
        switch ( action_vallet )
        {
        case 1:
            std::println( "\nСколько дохода добавить в этот счет?" );
            std::cin >> new_balance;
            base_vallet.value().add_balance(vallet_card_info, new_balance);
            break;
        case 2:
            std::println( "\nСколько расходов добавить в этот счет?" );
            std::cin >> new_balance;
            base_vallet.value().minus_balance(vallet_card_info, new_balance);
            break;
        case 3: {
            base_vallet.value().vallets_list( vallet );
            std::println( "Выберети счет для перевода" );
            std::cin >> vallet_to;
            auto vallet_card_to = base_vallet.value().vallet_card( vallet_to );
            std::println( "\nСколько перевести?" );
            std::cin >> new_balance;
            base_vallet.value().remittance_balance(vallet_card_info, vallet_card_to, new_balance);
            base_vallet.value().vallet_card( vallet_to );
            break;
        }
        case 4: {
            base_vallet.value().vallets_list( vallet );
            std::println( "Выберети счет для списания" );
            std::cin >> vallet_to;
            auto vallet_card_from = base_vallet.value().vallet_card( vallet_to );
            std::println( "\nСколько перевести?" );
            std::cin >> new_balance;
            base_vallet.value().to_up_balance(vallet_card_info, vallet_card_from, new_balance);
            base_vallet.value().vallet_card( vallet_to );
            break;
        }
        case 0:
            break;
        default:
            break;
        }
    } while ( action_vallet );
    
} 

int main()
{
    int menu = -1;
    int vallet = -1;
    float value;
    std::optional< BaseVallet > base_vallet;

    std::string name;
    std::string description;


    do {
        std::println( "1. Создать счет." );
        std::println( "2. Посмотреть список счетов." );
        // std::println( "2. Посмотреть баланс." );
        // std::println( "3. Добавить денег." );
        // std::println( "4. Убавить денег." );
        // std::println( "5. Посмотреть транзакции." );
        std::println( "0. Выход." );
        std::cin >> menu;

        switch (menu)
        {
        case 1:
            std::println( "\nНазвание счета." );
            std::getline( std::cin >> std::ws, name );
            std::println( "Описание счета." );
            std::getline( std::cin >> std::ws, description );
            base_vallet = BaseVallet( name, description );
            std::println( "\nСчет создан.\n" );
            break;
        case 2:
            do {
                base_vallet.value().vallets_list();
                std::println( "\nВыберите элемент c которым взаимодействовать , вернуться назад 0: " );
                std::cin >> vallet;
                actions_with_vallet(vallet, base_vallet);
            } while ( vallet );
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