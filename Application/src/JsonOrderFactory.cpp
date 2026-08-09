#include <Factory/JsonOrderFactory.h>

#include <iostream>

std::optional<Order> JsonOrderFactory::FromJson(nlohmann::json& json)
{
	Order order;

	try {
		order.setId(json.at("_id"));
		order.setProductId(json.at("product_id"));
		order.setStockNumber(json.at("stock_number"));
		order.setName(json.at("name"));
		order.setEmail(json.at("email"));
		order.setAddress(json.at("address"));
		order.setStatus(Order::StatusFromString(json.at("status")));
	} catch (const std::exception& err)
		
	{
		std::cout << "One or more fields are missing from this json object" << std::endl;

		return {};
	};

	return { order };
};

nlohmann::json JsonOrderFactory::ToJson(const Order& order)
{
	nlohmann::json json = nlohmann::json::object();

	json["_id"] = order.getId();
	json["product_id"] = order.getProductId();
	json["stock_number"] = order.getStockNumber();
	json["name"] = order.getName();
	json["email"] = order.getEmail();
	json["address"] = order.getAddress();
	json["status"] = Order::StatusToString(order.getStatus());

	return json;
};

