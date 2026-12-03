#pragma once
#include <base.hpp>
#include <map>
#include <string>

class BaseVallet : public Base
{
public:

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
        
    auto set_balance( float value ) noexcept -> float; 

    auto add_balance( float value ) noexcept -> float; 

    auto minus_balance( float value ) noexcept -> float; 
    
    auto print_transactions() noexcept -> void;

    auto print_tansaction( float value ) noexcept -> void;

private:

    std::map< int, Transaction > transactions;
    
protected:

    auto add_transactions( float value ) noexcept -> void;

    // BaseVallet() : balance_( 0.0f ) {};
    // ~BaseVallet() {};
}; // BaseVallet