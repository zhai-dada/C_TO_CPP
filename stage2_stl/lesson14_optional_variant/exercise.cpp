#include <algorithm>
#include <any>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <typeinfo>
#include <variant>

#include "lesson_check.h"

// TODO 1：纯数字串返回整数，否则 nullopt（注意用 error_code/try-catch 避免异常）
std::optional<int> parse_int(const std::string &s)
{
	try
	{
		std::size_t pos = 0;
		int res = std::stoi(s, &pos);
		if(pos == s.size())
		{
			return res;
		}
		return std::nullopt;
	}
	catch(...)
	{
		return std::nullopt;
	}
}

// TODO 2：数字返回 int，否则返回字符串
std::variant<int, std::string> parse_value(const std::string &s)
{
	if(auto n = parse_int(s))
	{
		return *n;
	}
	return s;
}

// TODO 3：把 int 装进 std::any
std::any make_any(int v)
{
	return v;
}

// TODO 4：统计数字字符个数
std::size_t count_digits(std::string_view sv)
{
	return static_cast<std::size_t>(std::count_if(sv.begin(), sv.end(), [](char c){return (c >= '0' && c <= '9');}));
}

// TODO 5：用 filesystem::exists 的 error_code 重载
bool file_exists(const std::string &p)
{
	std::error_code ec;
	return std::filesystem::exists(p, ec);
}

// TODO 6：置位
std::byte set_bit(std::byte b, unsigned bit)
{
	return (b | (std::byte{1} << bit));
}

int main()
{
	auto n = parse_int("42");
	CHECK(n.has_value());
	if (n)
		CHECK_EQ(*n, 42);
	CHECK(!parse_int("oops").has_value());

	auto v1 = parse_value("123");
	CHECK(std::holds_alternative<int>(v1));
	if (std::holds_alternative<int>(v1))
		CHECK_EQ(std::get<int>(v1), 123);
	auto v2 = parse_value("hi");
	CHECK(std::holds_alternative<std::string>(v2));
	if (std::holds_alternative<std::string>(v2))
	{
		CHECK_EQ(std::get<std::string>(v2), std::string("hi"));
	}

	std::any a = make_any(7);
	CHECK(a.has_value());
	if (a.type() == typeid(int))
		CHECK_EQ(std::any_cast<int>(a), 7);

	CHECK_EQ(count_digits("a1b22"), 3u);
	CHECK(file_exists("/tmp"));

	CHECK_EQ(std::to_integer<int>(set_bit(std::byte{0}, 3)), 8);
	CHECK_REPORT();
}
