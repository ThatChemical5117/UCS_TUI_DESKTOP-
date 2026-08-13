#include <exception>
#include <Factory/PCComponentFactory.h>

std::optional<PCComponent> PCComponentFactory::FromJson(const nlohmann::json& json)
{
	PCComponent component;		

	try{
		component = { 
			json.at("_id"), 
			json.at("name"),
			json.at("component_code"),
			json.at("description"),
			json.at("price")
		};
	} catch (const std::exception& err)
	{
		return {};
	}

	return component;
}


nlohmann::json PCComponentFactory::ToJson(const PCComponent& component)
{
	nlohmann::json jsonObject = nlohmann::json::object();

	jsonObject["_id"] = component.getId();
	jsonObject["name"] = component.getName();
	jsonObject["component_code"] = component.getComponentCode();
	jsonObject["description"] = component.getDescription();
	jsonObject["price"] = component.getPrice();

	return jsonObject;
};
