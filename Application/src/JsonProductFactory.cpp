#include <Factory/JsonProductFactory.h>
#include <iostream>

std::optional<Product> JsonProductFactory::FromJson(nlohmann::json& json)
{
	std::cout << json << std::endl;

	return {};
};
