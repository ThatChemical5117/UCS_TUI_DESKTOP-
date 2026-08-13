#pragma once
#include <optional>
#include <nlohmann/json.hpp>


#include <Core/Model/PCComponent.h>

class PCComponentFactory
{
public:
	static std::optional<PCComponent> FromJson(const nlohmann::json& json);
	static nlohmann::json ToJson(const PCComponent& component);
};
