#pragma once

#include <cstdint>

template<class T, T v>
struct integral_constant
{
    static constexpr T value = v;
    using value_type = T;
    using type = integral_constant;
    constexpr operator value_type() const noexcept { return value; }
    constexpr value_type operator()() const noexcept { return value; }
};

using true_type = integral_constant<bool, true>;
using false_type = integral_constant<bool, false>;

template<class T> struct remove_cv { using type = T; };
template<class T> struct remove_cv<const T> { using type = T; };
template<class T> struct remove_cv<volatile T> { using type = T; };
template<class T> struct remove_cv<const volatile T> { using type = T; };
 
template<class T> struct remove_const { using type = T; };
template<class T> struct remove_const<const T> { using type = T; };
 
template<class T> struct remove_volatile { using type = T; };
template<class T> struct remove_volatile<volatile T> { using type = T; };


template<class T> struct remove_reference { typedef T type; };
template<class T> struct remove_reference<T&> { typedef T type; };
template<class T> struct remove_reference<T&&> { typedef T type; };

template<class T> struct is_reference : false_type {};
template<class T> struct is_reference<T&> : true_type {};
template<class T> struct is_reference<T&&> : true_type {};

template< class T >
using remove_reference_t = typename remove_reference<T>::type;


namespace detail
{
    template<class T>
    struct type_identity { using type = T; };
 
    template<class T>
    auto try_add_lvalue_reference(int) -> type_identity<T&>;
    template<class T>
    auto try_add_lvalue_reference(...) -> type_identity<T>;
 
    template<class T>
    auto try_add_rvalue_reference(int) -> type_identity<T&&>;
    template<class T>
    auto try_add_rvalue_reference(...) -> type_identity<T>;

    template<class T>
    auto try_add_pointer(int)
      -> type_identity<typename remove_reference_t<T>*>;
 
    template<class T>
    auto try_add_pointer(...)
      -> type_identity<T>;
}
 
template<class T>
struct add_lvalue_reference
    : decltype(detail::try_add_lvalue_reference<T>(0)) {};
 
template<class T>
struct add_rvalue_reference
    : decltype(detail::try_add_rvalue_reference<T>(0)) {};

template< class T >
using add_rvalue_reference_t = typename add_rvalue_reference<T>::type;


template<class T> struct is_lvalue_reference     : false_type {};
template<class T> struct is_lvalue_reference<T&> : true_type {};

template<typename T>
constexpr T&& forward(typename remove_reference<T>::type& t) noexcept {
    return static_cast<T&&>(t);
}

template<typename T>
constexpr T&& forward(typename remove_reference<T>::type&& t) noexcept {
    return static_cast<T&&>(t);
}


template< class T >
add_rvalue_reference_t<T> declval() noexcept;

template<bool B, class T, class F>
struct conditional { using type = T; };
 
template<class T, class F>
struct conditional<false, T, F> { using type = F; };

template<class T>
struct is_array : false_type {};
 
template<class T>
struct is_array<T[]> : true_type {};
 
template<class T, size_t N>
struct is_array<T[N]> : true_type {};

template< class T >
constexpr bool is_array_v = is_array<T>::value;
 
template<class T>
struct add_pointer : decltype(detail::try_add_pointer<T>(0)) {};

template<class T>
struct remove_extent { using type = T; };
 
template<class T>
struct remove_extent<T[]> { using type = T; };
 
template<class T, size_t N>
struct remove_extent<T[N]> { using type = T; };

template<class T> struct is_const          : false_type {};
template<class T> struct is_const<const T> : true_type {};

template<class T>
struct is_function : integral_constant<
    bool,
    !is_const<const T>::value && !is_reference<T>::value
> {};

template<class T>
struct decay
{
private:
    using U = remove_reference_t<T>;
public:
    using type = conditional<
        is_array<U>::value,
        typename add_pointer<typename remove_extent<U>::type>::type,
        typename conditional<
            is_function<U>::value,
            typename add_pointer<U>::type,
            typename remove_cv<U>::type
        >::type>::type;
};

template< bool B, class T, class F >
using conditional_t = typename conditional<B,T,F>::type;

template< class T >
using decay_t = typename decay<T>::type;


template<class T>
struct is_pointer : false_type {};
 
template<class T>
struct is_pointer<T*> : true_type {};
 
template<class T>
struct is_pointer<T* const> : true_type {};
 
template<class T>
struct is_pointer<T* volatile> : true_type {};
 
template<class T>
struct is_pointer<T* const volatile> : true_type {};

template< class T >
constexpr bool is_pointer_v = is_pointer<T>::value;


template<class T>
struct is_member_function_pointer_helper : false_type {};
 
template<class T, class U>
struct is_member_function_pointer_helper<T U::*> : is_function<T> {};
 
template<class T>
struct is_member_function_pointer 
    : is_member_function_pointer_helper<typename remove_cv<T>::type> {};

template< class T >
constexpr bool is_member_function_pointer_v = is_member_function_pointer<T>::value;