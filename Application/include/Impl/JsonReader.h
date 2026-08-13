#pragma once
#include <exception>
#include <fstream>
#include <functional>
#include <optional>
#include <unordered_map>
#include <iostream>

// JSON Library
#include <nlohmann/json.hpp>

// Custom interface and file classes
#include <Core/Interface/ReadInterface.h>
#include <Core/FileManager.h>

// class definition
template<typename T>
class JsonReader: public ReadInterface<T>
{
private:
	FileManager m_file;
	std::function<std::optional<T> (const nlohmann::json& json)> m_jsonObjectParser;
public:

	JsonReader(const std::string& filename, std::function<std::optional<T> (const nlohmann::json& json)> jsonObjectParser);

	std::unordered_map<std::string, T> Read() override final;
};

// ==================================================================================================================================
// Implementation
template<typename T>
JsonReader<T>::JsonReader(const std::string& filename, std::function<std::optional<T> (const nlohmann::json& json)> jsonObjectParser)
	: m_file { filename, ".json"}, m_jsonObjectParser { jsonObjectParser } {};

template <typename T>
std::unordered_map<std::string, T> JsonReader<T>::Read()
{
	std::unordered_map<std::string, T> storage;

	m_file.Read([&storage, this](std::ifstream& stream) -> void {
		try{
			nlohmann::json data = nlohmann::json::parse(stream);
			for (nlohmann::json& object: data)
			{
				std::optional<T> result = m_jsonObjectParser(object);

				if (result.has_value())
					storage.emplace(result.value().getComponentCode(), result.value());
			}
		} catch (const std::exception& err){
			return;
		}
	});

	return storage;
}
