#include <algorithm>
#include <any>
#include <cstddef>
#include <filesystem>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

// 返回可能成功可能失败的情况
std::optional<int> parse_int(const std::string &s)
{
	try
	{
		std::size_t pos = 0;
		int value = std::stoi(s, &pos);
		if (pos == s.size())
		{
			return value;
		}
		return std::nullopt;
	}
	catch (...)
	{
		return std::nullopt;
	}
}

std::variant<int, std::string> parse_value(const std::string &s)
{
	if (auto n = parse_int(s))
	{
		return *n;
	}
	return s;
}

std::any make_any(int v)
{
	return v;
}

std::size_t count_digits(std::string_view sv)
{
	return static_cast<std::size_t>(std::count_if(sv.begin(), sv.end(), [](char c){ return c >= '0' && c <= '9'; }));
}

bool file_exists(const std::string &p)
{
	std::error_code ec;
	return std::filesystem::exists(p, ec);
}

std::byte set_bit(std::byte b, unsigned bit)
{
	return b | (std::byte{1} << bit);
}

int main()
{
	auto n = parse_int("42");
	std::cout << "parse_int(42) = " << (n ? *n : -1) << '\n';
	std::cout << "variant int = " << std::get<int>(parse_value("123")) << '\n';
	std::cout << "digits = " << count_digits("a1b22") << '\n';
	std::cout << "/tmp exists = " << file_exists("/tmp") << '\n';
	std::cout << "bit3 = " << std::to_integer<int>(set_bit(std::byte{0}, 3)) << '\n';
	return 0;
}
