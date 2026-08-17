#pragma once
#include <optional>

#include <nlohmann/json.hpp>
#include <Core/Model/Product.h>

// Factory methods to create Products

class ProductFactory
{
private:
	ProductFactory() = default;	
public:
	static std::optional<Product> FromJson(const nlohmann::json& json);
	static nlohmann::json ToJson(const Product& product);
};
