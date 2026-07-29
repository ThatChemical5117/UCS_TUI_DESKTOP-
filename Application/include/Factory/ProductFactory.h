#pragma once
#include <vector>
#include <optional>

#include <Model/Product.h>

// Static class to hold factory methods
class ProductFactory
{
private:
	ProductFactory() = default;	
public:
	static std::optional<Product> FromString(const std::vector<std::string>& strings);
	static std::string ToString(const Product& product);
};
