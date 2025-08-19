#ifndef _FG_COMMON_H
#define _FG_COMMON_H

#if !defined(USE_POINTER_AS_INDEX)
#define USE_POINTER_AS_INDEX 0
#endif

#if !defined(FG_DEFAULT_NODE_ACCESS)
#define FG_DEFAULT_NODE_ACCESS V_INDIRECT
#endif
#if !defined(FG_DEFAULT_EDGE_ACCES)
#define FG_DEFAULT_EDGE_ACCESS E_INDIRECT
#endif

#include "common_defines.h"

#include <compare>
#include <concepts>
#include <iterator>
#include <type_traits>


namespace fg {
#if defined(FG_DEBUG)
static constexpr bool DEBUG = true;
#else
static constexpr bool DEBUG = false;
#endif

struct NoneType {};
template <typename T>
using EnableIfNone  = typename std::enable_if_t<std::is_same_v<NoneType, T>, T>;
template <typename T>
using DisableIfNone = typename std::enable_if_t<!std::is_same_v<NoneType, T>, T>;
template <typename T>
concept IsNone = std::is_same_v<NoneType, T>;

// this is a marker-type that marks a typelist as containing any types, i.e. TypeList::contains will always return true
// use this only for debugging or autocompletion purposes, since this messes with automatic size and alignment
// detection
struct AnyType  {};
template <typename T>
using EnableIfAny  = typename std::enable_if_t<std::is_same_v<AnyType, T>, T>;
template <typename T>
using DisableIfAny = typename std::enable_if_t<!std::is_same_v<AnyType, T>, T>;
template <typename T>
concept IsAny = std::is_same_v<AnyType, T>;



// type that takes as input any type and does nothing upon construction
struct EmptyType {
    template<typename... Args>
    EmptyType(Args&&... args) { }
};


using uint = unsigned int;
static const constexpr uint NONE = -1;

// thin wrappers around uint for Node and Edge. this is only to be able to Nodes and Edges interchangeably with uint,
// but have both of these types be distinct from each other. since implicit conversions are not transitive, a Node
// cannot implicitly become an Edge or vice versa.


namespace detail {
    template<typename T>
    concept can_add_1 = requires(T x) { {x + 1} -> std::same_as<T>; };

    template<typename T>
    concept can_sub_1 = requires(T x) { {x - 1} -> std::same_as<T>; };
}

// uint wrapper signifying a Node. Can be implicitly converted to and from uint.
template<typename T, int discriminator = 0>
struct IndexType {
    using _internal_type = T; // TODO

    _internal_type idx;

    constexpr IndexType() requires std::is_default_constructible_v<_internal_type> : idx() {};
    constexpr IndexType(const _internal_type& idx) : idx(idx) {}
    
    constexpr IndexType(const IndexType &)            = default;
    constexpr IndexType(IndexType &&)                 = default;
    constexpr IndexType &operator=(const IndexType &) = default;
    constexpr IndexType &operator=(IndexType &&)      = default;

    explicit constexpr operator _internal_type() const {
        return idx;
    }
    // TODO this is hacky so we dont get too many errors
    constexpr operator _internal_type() const requires std::is_same_v<_internal_type, uint> {
        return idx;
    }

    constexpr IndexType next() {
        return std::next(idx);
    }
    constexpr IndexType next() requires detail::can_add_1<_internal_type> {
        return { idx + 1 };
    }
    constexpr IndexType prev() {
        return std::prev(idx);
    }
    constexpr IndexType prev() requires detail::can_sub_1<_internal_type> {
        return { idx - 1 };
    }

    constexpr IndexType operator++() {
        return ++idx;
    }
    constexpr IndexType operator++(int) {
        return idx++;
    }
    constexpr IndexType operator--() {
        return --idx;
    }
    constexpr IndexType operator--(int) {
        return idx--;
    }
    constexpr IndexType operator+(IndexType& other) { // TODO requires _internal_type to be integral
        return { idx + other.idx };
    }
    constexpr IndexType operator-(IndexType& other) {
        return { idx - other.idx };
    }

    constexpr std::strong_ordering operator<=>(const IndexType&) const = default;
};

template<typename T>
struct IterWrapper {
    T _begin;
    T _end;

    IterWrapper(T&& begin, T&& end) : _begin(begin), _end(end) {}

    T& begin() {
        return _begin;
    }

    T& end() {
        return _end;
    }
};


// TODO define tiny optionals for NodeIndex and EdgeIndex


template<typename t>
struct Pair { 
    t first;
    t second;

    constexpr Pair(t first, t second) : first(first), second(second) { }
};

using IntPair  = Pair<int>;
using UIntPair = Pair<uint>;

}

#endif // #indef _FG_COMMON_H