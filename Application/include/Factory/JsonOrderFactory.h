#pragma once

#include <optional>
#include <Model/Order.h>

#include <nlohmann/json.hpp>

class JsonOrderFactory{
private:
	JsonOrderFactory() = default;
public:
	static std::optional<Order> FromJson(nlohmann::json& json);
	static nlohmann::json ToJson(const Order& product);
};
