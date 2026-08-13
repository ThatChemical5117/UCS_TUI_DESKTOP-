#include <Factory/ProductFactory.h>
#include <Factory/PCComponentFactory.h>

#include <iostream>

std::optional<Product> ProductFactory::FromJson(const nlohmann::json& json)
{

	Product product;
	try {
		product = {
			json.at("_id"),
			json.at("name"),
			json.at("component_code"),
			json.at("description"),
			json.at("price"),
			json.at("stock_count"),
			json.at("category")
		};
		nlohmann::json object = json.at("components");

		for (std::string string: object)
		{
			product.AddComponent(string);
		};

		std::cout << product.getComponentCode() << std::endl;

	} catch (const std::exception& err) {
		std::cout << "JSON object is malformed: NO OBJECT OUTPUT" << std::endl;
		std::cout << err.what() << std::endl;
		return {};
	}
	return product;
};

nlohmann::json ProductFactory::ToJson(const Product& product)
{
	nlohmann::json components_json = nlohmann::json::array();

	for (std::string component: product.getComponents())
	{
		components_json.push_back(component);
	}

	std::cout << "Got too here" << std::endl;

	// Use the existing PCComponent factory method to create the base object part
	nlohmann::json productJson = PCComponentFactory::ToJson(product);

	// Add components unique to Product
	productJson["stock_count"] = product.getStockCount();
	productJson["components"] = components_json;

	return productJson;
}


