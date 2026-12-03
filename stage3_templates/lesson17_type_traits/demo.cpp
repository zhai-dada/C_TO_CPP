#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T, typename = void>
struct has_size : std::false_type
{
};

template <typename T>
struct has_size<T, std::void_t<decltype(std::declval<T>().size())>> : std::true_type
{
};

template <typename T>
const char *kind_of()
{
    if constexpr (std::is_integral_v<T>)
    {
        return "integral";
    }
    else if constexpr (std::is_floating_point_v<T>)
    {
        return "float";
    }
    else
    {
        return "other";
    }
}

template <typename T>
auto abs_value(T v)
{
    if constexpr (std::is_signed_v<T>)
    {
        return v < 0 ? -v : v;
    }
    else
    {
        return v;
    }
}

int main()
{
    std::cout << kind_of<int>() << ' ' << kind_of<double>() << ' '
              << kind_of<std::string>() << '\n';
    std::cout << "abs(-5)=" << abs_value(-5) << " abs(7u)=" << abs_value(7u) << '\n';
    std::cout << "vector has size: " << has_size<std::vector<int>>::value << '\n';
    std::cout << "int has size: " << has_size<int>::value << '\n';
    return 0;
}
