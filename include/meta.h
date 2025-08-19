#ifndef _FG_META_H
#define _FG_META_H

#include "common.h"
#include <array>
#include <algorithm>
#include <type_traits>

namespace fg {

    namespace detail {
        // TODO use this with MSVC
        // TODO dont require default construction
        // requires the type to be default constructible and default comparable
        template<typename T>
        static inline constexpr bool has_tail_padding(std::size_t n) {
            using t_arr = std::array<std::byte, sizeof(T)>;
            // declare two values of type T, with the second value being a copy of the first
            T value_1;
            T value_2 = value_1;
            // set the later bytes of value_1 to 0x00 and the later bytes of value_2 to 0xFF, making them different
            for(int i = 0; i < n; i++) {
                // copy values into byte-arrays, so we can modify the byte object representation
                t_arr t1_mem = std::bit_cast(value_1);
                t1_mem[sizeof(T) - (i + 1)] = static_cast<std::byte>(0x00);
                T t1 = std::bit_cast<T, t_arr>(t1_mem);
                
                t_arr t2_mem = std::bit_cast(value_2);
                t2_mem[sizeof(T) - (i + 1)] = static_cast<std::byte>(0xFF);
                T t2 = std::bit_cast<T, t_arr>(t2_mem);

                // if T has tail-padding modifying any of the last n bytes will not alter the value of either t1 or t2.
                // they should therefore still be equal. if any of the last n bytes are not tail-padding we will have
                // unequally modified some member of value1 and value2, thus t1 and t2 will no longer be equal.
                if(t1 != t2) return false;
            }

            // the modifications caused no difference, so the last n bytes do not matter for the object representation
            return true;
        }

        template<typename t>
        struct required_size_helper : t {
            // compilers adhering to the common vendor ABI will place _fg_data_placeholder after the last member of t,
            // possibly with padding to satisfy the alignment requirements of uint. this means that _fg_data_placeholder is
            // possibly contained within the tailpadding of t. the offset of _fg_data_placeholder is then an upper bound for
            // the amount of bytes actually necessary to hold a value of type t.
            uint _fg_data_placeholder;
        };

        template<typename t>
        static inline constexpr std::size_t required_size_f() {
            // return offsetof(required_size_helper<t>, _fg_data_placeholder);
            return offsetof(required_size_helper<t>, _fg_data_placeholder);
        }

        template<typename t>
        static inline constexpr std::size_t required_size = required_size_f<t>();
    }
    

    template <typename... Ts>
    struct TypeList {
        // this type should not be constructable in any way
        TypeList()                            = delete;
        TypeList(const TypeList &)            = delete;
        TypeList(TypeList &&)                 = delete;
        TypeList &operator=(const TypeList &) = delete;
        TypeList &operator=(TypeList &&)      = delete;

        static constexpr inline std::size_t length = sizeof...(Ts);
        static constexpr std::size_t size      = std::max<std::size_t>({ 1, sizeof(Ts)... });
        static constexpr std::size_t alignment = std::max<std::size_t>({ 1, alignof(Ts)... });

        template <typename T> using add = TypeList<Ts..., T>;

        template <typename T>
        static constexpr inline bool contains = ((std::is_same_v<Ts, T> || std::is_same_v<Ts, AnyType>) || ...);

        template <std::size_t n>
        static constexpr inline bool has_tail_padding =
            (detail::has_tail_padding<Ts, n>() && ...);

        template <typename T>
        static constexpr inline std::size_t size_with_T = has_tail_padding<sizeof(T)> ? size : size; // TODO
    };

    namespace detail {
        template <typename T>
        struct type_list_helper : std::false_type {};
        template <typename... Ts>
        struct type_list_helper<TypeList<Ts...>> : std::true_type {};
    }

    template <typename T>
    concept TypeListT = detail::type_list_helper<T>::value;
    
    
    template <typename T, T... ls>
    struct TList {
        using ElementType = T;

        template<T e>
        using add = TList<T, e, ls...>;

        static consteval bool contains(const T e) {
            return ((e == ls) || ...);
        }

        static consteval std::size_t length() {
            return 0; // TODO
        }
    };

    namespace detail {
        template <typename T>
        struct t_list_helper : std::false_type {};
        template <typename T, T... ls>
        struct t_list_helper<TList<T, ls...>> : std::true_type {};
    }
    
    template <typename T>
    concept TListT = detail::t_list_helper<T>::value;

    namespace detail {
        template<bool condition, auto then, auto or_else>
        struct constexpr_if_helper;

        template<auto then, auto or_else>
        struct constexpr_if_helper<true, then, or_else> {
            static constexpr decltype(then) value = then;
        };

        template<auto then, auto or_else>
        struct constexpr_if_helper<false, then, or_else> {
            static constexpr decltype(or_else) value = or_else;
        };
    }

    // https://stackoverflow.com/a/66607789
    template<bool condition, typename then_t, typename or_else_t>
    constexpr decltype(auto) constexpr_if(then_t&& then_v, or_else_t&& else_v) {
        if constexpr(condition) {
            return std::forward<then_t>(then_v);
        } else {
            return std::forward<or_else_t>(else_v);
        }
    }
    #define CONSTEXPR_IF(IF_EXPR, THEN_EXPR, ELSE_EXPR) \
    ([&]() { \
        if constexpr (IF_EXPR) {\
            return THEN_EXPR;\
        } else {\
            return ELSE_EXPR; \
        } \
    }())

    // https://stackoverflow.com/a/63821213
    template<std::size_t N, std::semiregular T>
    constexpr auto array_repeat(const T& value) -> std::array<T, N> {
        std::array<T, N> ret;
        ret.fill(value);
        return ret;
    }

}

#endif