#include <base_vallet.hpp>
#include <chrono>
#include <iostream>
#include <format>
#include <print>

auto BaseVallet::add_transactions( float value ) noexcept -> void
{
    auto curent_time    = std::chrono::system_clock::now();
    auto map_count      = BaseVallet::transactions.size() + 1;

    Transaction transaction;

    transaction.id              = map_count;
    transaction.from            = "";
    transaction.to              = "";
    transaction.amount          = value;
    transaction.description     = "";
    transaction.amount_from     = 0;
    transaction.amount_to       = 0;
    transaction.created_date    = std::format("{:%Y-%m-%d %H:%M:%S}", curent_time);

    transactions[ map_count ] = transaction;
}


auto BaseVallet::print_transactions() noexcept -> void
{
    for ( const auto& [ id, transaction ] : transactions )
        std::cout << id << "\t" << transaction.id
                                << transaction.from
                                << transaction.to
                                << transaction.amount
                                << transaction.description
                                << transaction.amount_from
                                << transaction.amount_to
                                << transaction.created_date << std::endl;
}


auto BaseVallet::set_balance( float value ) noexcept -> float
{
    Base::set_balance( value );
    add_transactions( value);
}


auto BaseVallet::add_balance( float value ) noexcept -> float
{
    Base::add_balance( value );
    add_transactions( value );
}


auto BaseVallet::minus_balance( float value ) noexcept -> float
{
    Base::minus_balance( value );
    add_transactions( value);
}