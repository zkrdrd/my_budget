#pragma once

class Base {
public:

    /// @brief Get current balance
    /// @return Corrent balance
    auto get_balance() const noexcept -> float;

    /// @brief Set new balance value
    /// @param value - new balance 
    /// @return New balance
    auto set_balance( float value ) noexcept -> float;

    /// @brief Add count to the balance
    /// @param value - amount
    /// @return Added balance
    auto add_balance( float value ) noexcept -> float;

    /// @brief Minux count from the balance 
    /// @param value - amount
    /// @return Minused balance
    auto minus_balance( float value ) noexcept -> float;

    explicit Base() : balance_(0.0f) {};
    virtual ~Base() {};

protected:
    float balance_;
}; // Base