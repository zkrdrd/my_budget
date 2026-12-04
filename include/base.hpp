#pragma once
#include <map>
#include <string>
#include <uuid7.hpp>
#include <makros.hpp>
#include <tuple>


class Base {
protected:

    struct ValletInfo
    {
        std::string name;
        std::string description;
        float balance;
    };

    inline static std::map< int, std::string >        vallets{};
    inline static std::map< std::string, ValletInfo > vallet_cards{};
    //inline static int                                 next_key_ = 0;


public:

    /// @brief Print all vallets
    /// @param skip_id id for skiping 
    auto vallets_list( int skip_id = 0 ) -> void;

    /// @brief Print selected vallet card info
    /// @param value id vallet list
    /// @return std::map< std::string, Base::ValletInfo >::iterator
    auto vallet_card( int value ) -> VALLET_INFO_ITERATOR;

    /// @brief add balance vallet
    /// @param to_vallet std::map< std::string, Base::ValletInfo >::iterator
    /// @param new_balance variable for add to balance
    /// @return value field balance from std::map< std::string, Base::ValletInfo >::iterator
    auto add_balance( VALLET_INFO_ITERATOR to_vallet, float new_balance ) -> float;
    
    /// @brief minus balance vallet
    /// @param to_vallet std::map< std::string, Base::ValletInfo >::iterator
    /// @param new_balance variable for minus from balance
    /// @return value field balance from std::map< std::string, Base::ValletInfo >::iterator
    auto minus_balance( VALLET_INFO_ITERATOR to_vallet, float new_balance ) -> float;

    /// @brief remittance balanc betven two vallets
    /// @param from_vallet debiting vallet
    /// @param to_vallet add vallet
    /// @param amount debit admmount
    auto remittance_balance( VALLET_INFO_ITERATOR from_vallet, VALLET_INFO_ITERATOR to_vallet, float amount ) -> std::tuple< float, float >;

    /// @brief remittance balanc betven two vallets
    /// @param to_vallet add vallet
    /// @param from_vallet debiting vallet
    /// @param amount debit admmount
    auto to_up_balance( VALLET_INFO_ITERATOR to_vallet, VALLET_INFO_ITERATOR from_vallet, float amount ) -> std::tuple< float, float >;


    Base( std::string name, std::string description )
    {
        std::string uuid = uuid7::generate().to_string();

        auto vallets_size = vallets.size() + 1;

        ValletInfo vallet_info;

        vallet_info.name = name;
        vallet_info.description = description;
        vallet_info.balance = 0.0f;
        
        vallets[ vallets_size ] = uuid;
        vallet_cards[ uuid ] = vallet_info;
    }
    ~Base() {}

    
}; // Base