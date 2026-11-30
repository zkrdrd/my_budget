#include <base.hpp>

float Base::get_balance() const {
    return static_cast< float >( balance_ );
}


template< typename T >
    requires ( std::is_arithmetic_v< T > )
T Base::set_balance( T value )
{
    balance_ = static_cast< decltype( balance_ ) >( value );
    return value;
}


template< typename T >
    requires ( std::is_arithmetic_v< T > )
T Base::add_balance( T value )
{
    balance_ += static_cast< decltype( balance_ ) >( value );
    return static_cast< T >( balance_ );
}


template< typename T >
    requires ( std::is_arithmetic_v< T > )
T Base::minus_balance( T value )
{
    balance_ -= static_cast<decltype( balance_ )>( value );
    return static_cast< T >( balance_ );
}


template int        Base::set_balance< int >        ( int );
template int        Base::add_balance< int >        ( int );
template int        Base::minus_balance< int >      ( int );
template float      Base::set_balance< float >      ( float );
template float      Base::add_balance< float >      ( float );
template float      Base::minus_balance< float >    ( float );
template short      Base::set_balance< short >      ( short );
template short      Base::add_balance< short >      ( short );
template short      Base::minus_balance< short >    ( short );
template char       Base::set_balance< char >       ( char );
template char       Base::add_balance< char >       ( char );
template char       Base::minus_balance< char >     ( char );
template long       Base::set_balance< long >       ( long );
template long       Base::add_balance< long >       ( long );
template long       Base::minus_balance< long >     ( long );