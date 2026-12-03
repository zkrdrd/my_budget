#include <base_vallet.hpp>
#include <chrono>
#include <iostream>
#include <format>
#include <print>

auto BaseVallet::add_transactions( float value ) noexcept -> void
{
    auto curent_time    = std::chrono::floor< std::chrono::seconds > ( std::chrono::system_clock::now() );
    auto map_count      = BaseVallet::transactions.size() + 1;

    Transaction transaction;

    transaction.id              = map_count;
    transaction.from            = "";
    transaction.to              = "";
    transaction.amount          = value;
    transaction.description     = "";
    transaction.balance_from     = 0;
    transaction.balance_to       = 0;
    transaction.created_date    = std::format("{:%Y-%m-%d %H:%M:%S}", curent_time);

    transactions[ map_count ] = transaction;
} // add_transactions()


auto BaseVallet::print_transactions() noexcept -> void
{
    std::println( "\nИстория транзакций" );
    for ( const auto& [ id, transaction ] : transactions )
    {
        std::println( "ID: {}\tCreation date: {}", id, transaction.created_date );
    }
}

auto BaseVallet::print_tansaction( float value ) noexcept -> void
{
    auto transaction = transactions.find( value );
    if (transaction != transactions.end()) 
    {
        std::println("ID:               {}", transaction->second.id );
        std::println( "\tFrom:          {}", transaction->second.from );
        std::println( "\tTo:            {}", transaction->second.to );
        std::println( "\tAmount:        {}", transaction->second.amount );
        std::println( "\tDescription:   {}", transaction->second.description );
        std::println( "\tBalance from:  {}", transaction->second.balance_from );
        std::println( "\tBalance to:    {}", transaction->second.balance_to );
        std::println( "\tCreation date: {}", transaction->second.created_date );
    }
}

auto BaseVallet::set_balance( float value ) noexcept -> float
{
    auto new_balance = Base::set_balance( value );
    add_transactions( value);
    return new_balance;
}


auto BaseVallet::add_balance( float value ) noexcept -> float
{
    auto new_balance = Base::add_balance( value );
    add_transactions( value );
    return new_balance;
}


auto BaseVallet::minus_balance( float value ) noexcept -> float
{
    auto new_balance = Base::minus_balance( value );
    add_transactions( value);
    return new_balance;
}