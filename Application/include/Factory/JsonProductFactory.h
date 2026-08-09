#pragma once
#include <optional>
#include <Model/Product.h>

// JSON library
#include <nlohmann/json.hpp>


class JsonProductFactory
{
private:
	JsonProductFactory() = default;		
public:
	static std::optional<Product> FromJson(nlohmann::json& json);
	static nlohmann::json ToJson(const Product& product);
};

