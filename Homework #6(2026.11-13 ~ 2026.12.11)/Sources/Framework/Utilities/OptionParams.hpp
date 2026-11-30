#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>

namespace TUK
{
	class OptionParams final
	{
	public:
		// Inserts an empty value when the key is absent.
		[[nodiscard]] std::string& operator[](std::string_view key);

		// Returns an empty view when the key is absent.
		[[nodiscard]] std::string_view operator[](std::string_view key) const noexcept;
		[[nodiscard]] const std::string* FindValueByKey(std::string_view key) const noexcept;

	private:
		std::map<std::string, std::string, std::less<>> values;
	};

	inline std::string& OptionParams::operator[](std::string_view key)
	{
		auto position = values.lower_bound(key);
		if (position == values.end() || position->first != key)
		{
			position = values.emplace_hint(position, std::string(key), std::string{});
		}

		return position->second;
	}

	inline std::string_view OptionParams::operator[](std::string_view key) const noexcept
	{
		const std::string* value = FindValueByKey(key);
		return value ? std::string_view(*value) : std::string_view{};
	}

	inline const std::string* OptionParams::FindValueByKey(std::string_view key) const noexcept
	{
		const auto position = values.find(key);
		return position != values.end() ? &position->second : nullptr;
	}
}
