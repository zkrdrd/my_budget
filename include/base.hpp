#pragma once
#include <map>
#include <string>
#include <uuid7.hpp>

class Base {
public:

    // /// @brief Get current balance
    // /// @return Corrent balance
    // auto get_balance() const noexcept -> float;

    // /// @brief Set new balance value
    // /// @param value - new balance 
    // /// @return New balance
    // auto set_balance( float value ) noexcept -> float;

    // /// @brief Add count to the balance
    // /// @param value - amount
    // /// @return Added balance
    // auto add_balance( float value ) noexcept -> float;

    // /// @brief Minux count from the balance 
    // /// @param value - amount
    // /// @return Minused balance
    // auto minus_balance( float value ) noexcept -> float;

    auto vallets_list() noexcept -> void;

    Base( std::string name, std::string description )
    {
        auto vallets_size = vallets.size() + 1;

        Vallet vallet;

        vallet.uuid = uuid7::generate().to_string();
        vallet.name = name;
        vallet.description = description;
        vallet.balance = 0.0f;
        
        vallets[ vallets_size ] = vallet;

    }
    ~Base() {}

protected:

    struct Vallet
    {
        std::string uuid;
        std::string name;
        std::string description;
        float balance;
    };


    std::map< int, Vallet > vallets;
    
}; // Base