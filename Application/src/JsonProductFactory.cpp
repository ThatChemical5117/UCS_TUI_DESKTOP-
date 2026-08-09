#include <Factory/JsonProductFactory.h>
#include <iostream>

std::optional<Product> JsonProductFactory::FromJson(nlohmann::json& json)
{

	// Declare product
	Product product;
	try {
		// convert from json
		product.setId(json.at("_id"));
		product.setName(json.at("name"));
		product.setDescription(json.at("description"));
		product.setPrice(json.at("price"));
		product.setStockCount(json.at("stock_count"));
		product.setCategory(Product::CategoryFromString(json.at("category")));
	
	} catch (const std::exception& err)
	{
		std::cout << "One or more fields are missing from this json object" <<  std::endl;

		// return empty optional
		return {};
	}


	// return valid product
	return { product };
};


nlohmann::json JsonProductFactory::ToJson(const Product& product) {
	nlohmann::json json = nlohmann::json::object();

	json["_id"] = product.getId();
	json["name"] = product.getName();
	json["description"] = product.getDescription();
	json["price"] = product.getPrice();
	json["stock_count"] = product.getStockCount();
	json["category"] = Product::CategoryToString(product.getCategory());

	return json;
}
