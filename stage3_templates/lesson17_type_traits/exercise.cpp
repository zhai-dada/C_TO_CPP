#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "lesson_check.h"

template <typename T, typename = void>
struct has_size : std::false_type
{
};

template <typename T>
struct has_size<T, std::void_t<decltype(std::declval<T>().size())>>
	: std::true_type
{
};

template <typename T>
const char *kind_of();

template <typename T>
auto abs_value(T v);

// TODO 1：用 if constexpr 返回 "integral" / "float" / "other"
template <typename T>
const char *kind_of()
{
	if constexpr(std::is_integral_v<T>)
	{
		return "integral";
	}
	else if constexpr(std::is_floating_point_v<T>)
	{
		return "float";
	}
	return "other";
}

// TODO 2：有符号取绝对值，无符号直接返回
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
	CHECK_EQ(std::string(kind_of<int>()), std::string("integral"));
	CHECK_EQ(std::string(kind_of<double>()), std::string("float"));
	CHECK_EQ(std::string(kind_of<std::string>()), std::string("other"));

	CHECK_EQ(abs_value(-5), 5);
	CHECK_EQ(abs_value(7u), 7u);

	static_assert(has_size<std::vector<int>>::value);
	static_assert(!has_size<int>::value);
	CHECK(has_size<std::vector<int>>::value);
	CHECK(!has_size<int>::value);

	CHECK_REPORT();
}
