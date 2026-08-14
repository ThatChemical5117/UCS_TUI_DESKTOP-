#pragma once
#include <exception>
#include <fstream>
#include <functional>
#include <optional>
#include <unordered_map>

// JSON Library
#include <nlohmann/json.hpp>

// Custom interface and file classes
#include <Core/Interface/ReadInterface.h>
#include <Core/FileManager.h>

// class definition
template<typename Type>
class JsonReader: public ReadInterface<std::unordered_map<std::string, Type>>
{
private:
	FileManager m_file;
	std::function<std::optional<Type> (const nlohmann::json& json)> m_jsonObjectParser;
public:

	JsonReader(const std::string& filename, std::function<std::optional<Type> (const nlohmann::json& json)> jsonObjectParser);

	std::unordered_map<std::string, Type> Read() override final;
};

// ==================================================================================================================================
// Implementation
template<typename Type>
JsonReader<Type>::JsonReader(const std::string& filename, std::function<std::optional<Type> (const nlohmann::json& json)> jsonObjectParser)
	: m_file { filename, ".json"}, m_jsonObjectParser { jsonObjectParser } {};

template <typename Type>
std::unordered_map<std::string, Type> JsonReader<Type>::Read()
{
	std::unordered_map<std::string, Type> storage;

	m_file.Read([&storage, this](std::ifstream& stream) -> void {
		try{
			nlohmann::json data = nlohmann::json::parse(stream);
			for (nlohmann::json& object: data)
			{
				std::optional<Type> result = m_jsonObjectParser(object);

				if (result.has_value())
					storage.emplace(result.value().getComponentCode(), result.value());
			}
		} catch (const std::exception& err){
			return;
		}
	});

	return storage;
}
