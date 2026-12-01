#include <base.hpp>


auto Base::get_balance() const noexcept -> float {
    return balance_;
}


auto Base::set_balance( float value ) noexcept -> float
{
    balance_ = value;
    return value;
}


auto Base::add_balance( float value ) noexcept -> float
{
    balance_ += value;
    return balance_;
}


auto Base::minus_balance( float value ) noexcept -> float
{
    balance_ -= value;
    return balance_;
}


