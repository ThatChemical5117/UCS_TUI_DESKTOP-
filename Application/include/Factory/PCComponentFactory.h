#pragma once
#include <optional>
#include <nlohmann/json.hpp>

#include "Core/Model/PCComponent.h"


// PCComponent factory methods

class PCComponentFactory
{
public:
	// Create a PCComponent from JSON
	static std::optional<PCComponent> FromJson(const nlohmann::json& json);

	// Create a Json object from PCComponent
	static nlohmann::json ToJson(const PCComponent& component);
};
