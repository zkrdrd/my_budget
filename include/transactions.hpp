#pragma once
#include <map>
#include <chrono>
#include <print>

class Transactions
{
public:

    auto add_transactions( float value ) noexcept -> void;

    auto print_transactions() noexcept -> void;

    auto print_tansaction( float value ) noexcept -> void;

private:

    /// @brief Transaction information
    struct Transaction
    {
        int id; // Transaction id
        std::string from; // transaction from 
        std::string to; // transaction to
        float amount; // Amount transaction
        std::string description; // Descrition transaction
        float balance_from; // Balance value 'from' transaction
        float balance_to; // Balance value 'to' transaction 
        std::string created_date; // Transaction created date and time
    }; // Transaction

    /// @brief Transaction history
    std::map< int, Transaction > transactions;


}; // Transactions
