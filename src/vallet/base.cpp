#include <base.hpp>
#include <print>
#include <map>
#include <string>
#include <makros.hpp>
#include <tuple>

auto Base::vallets_list( int skip_id ) -> void
{
    std::println( "\nСписок счетов" );
    for ( const auto& [ id, vallet ] : vallets )
    {
        if ( id == skip_id ) {
            if ( vallets.size() == 1 ){
                std::println( "Список пуст" );
                return;
            }
            continue;
        }
        std::println( "ID: {}\tuuid: {}", id, vallet);
    }
}


auto Base::vallet_card( int value ) -> VALLET_INFO_ITERATOR
{
    auto vallet_uuid = vallets.find( value );
    auto vallet_info = vallet_cards.find( vallet_uuid->second );
    if ( vallet_info != vallet_cards.end() ) 
    {
        std::println( "\nName:        {}", vallet_info->second.name );
        std::println( "Desctiption: {}"  , vallet_info->second.description );
        std::println( "Balance:     {}"  , vallet_info->second.balance );
    }
    return vallet_info;
}


auto Base::add_balance( VALLET_INFO_ITERATOR to_vallet, float new_balance ) -> float
{
    to_vallet->second.balance += new_balance;
    return to_vallet->second.balance;
}


auto Base::minus_balance( VALLET_INFO_ITERATOR to_vallet, float new_balance ) -> float
{
    to_vallet->second.balance -= new_balance;
    return to_vallet->second.balance;
}

auto Base::remittance_balance( VALLET_INFO_ITERATOR from_vallet, VALLET_INFO_ITERATOR to_vallet, float amount ) -> std::tuple< float ,float >
{
    from_vallet->second.balance -= amount;
    to_vallet->second.balance += amount;
    return { from_vallet->second.balance, to_vallet->second.balance };
}

auto Base::to_up_balance( VALLET_INFO_ITERATOR to_vallet, VALLET_INFO_ITERATOR from_vallet, float amount ) -> std::tuple< float ,float >
{
    from_vallet->second.balance -= amount;
    to_vallet->second.balance += amount;
    return { from_vallet->second.balance, to_vallet->second.balance };
}

