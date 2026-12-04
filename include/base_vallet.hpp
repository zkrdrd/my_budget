#pragma once
#include <base.hpp>
#include <string>

class BaseVallet : public Base
{
public:
    
    // auto vallets_list() -> void
    // {
    //     Base::vallets_list();
    // }

    // auto vallet_card( int value ) -> std::map<std::string, Base::ValletInfo>::iterator
    // {
    //     return Base::vallet_card( value );
    // }
    // auto set_balance( float value ) noexcept -> float; 

    // auto add_balance( float value ) noexcept -> float; 

    // auto minus_balance( float value ) noexcept -> float; 


    BaseVallet( std::string name, std::string description ) : Base( name, description ) {}
    ~BaseVallet() {}
}; // BaseVallet