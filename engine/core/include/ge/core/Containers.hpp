#pragma once

#include <flat_map>
#include <inplace_vector>
#include <mdspan>

#if __has_include(<hive>)
    #include <hive>
    #define GE_HAS_STD_HIVE 1
#else
    #include <deque>
    #define GE_HAS_STD_HIVE 0
#endif

namespace ge 
{

    template <typename T, std::size_t Capacity>
    using InplaceVector = std::inplace_vector<T, Capacity>;

    template <typename Key, typename Value>
    using FlatMap = std::flat_map<Key, Value>;

    template <typename T, typename Extents = std::dextents<std::size_t, 2>>
    using MdSpan = std::mdspan<T, Extents>;

    #if GE_HAS_STD_HIVE
    template <typename T>
    using Hive = std::hive<T>;
    #else
    template <typename T>
    using Hive = std::deque<T>;
    #endif

}