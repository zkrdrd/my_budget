#pragma once
#include <concepts>

class Base {
public:
    float get_balance() const;

    template<typename T>
        requires ( std::is_arithmetic_v< T > )
    T set_balance( T value );

    template<typename T>
        requires ( std::is_arithmetic_v< T > )
    T add_balance( T value );

    /// @brief 
    /// @tparam T arithmetic types
    /// @param value 
    /// @return new balance
    template<typename T>
        requires ( std::is_arithmetic_v< T > )
    T minus_balance( T value );

protected:
    int balance_ = 0;
}; // Base


