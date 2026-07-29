#pragma once

#include <optional>
#include <vector>
#include <Model/Order.h>

class OrderFactory
{
private:
	OrderFactory() = default;
public:

	static std::optional<Order> FromString(const std::vector<std::string>& strings);
	static std::string ToString(const Order& order); 
};

