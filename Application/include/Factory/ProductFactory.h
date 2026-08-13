#pragma once
#include <optional>

#include <nlohmann/json.hpp>
#include <Core/Model/Product.h>

// Static class to hold factory methods
class ProductFactory
{
private:
	ProductFactory() = default;	
public:
	static std::optional<Product> FromJson(const nlohmann::json& json);
	static nlohmann::json ToJson(const Product& product);
};
