#pragma once
#include <fstream>
#include <unordered_map>

// From core Write interface and File Manager
#include "Core/Interface/WriteInterface.h"
#include "Core/Utils/FileManager.h"
#include "Core/Interface/RepositoryInterface.h"

#include <nlohmann/json.hpp>

template <typename T>
class JsonWriter : public WriteInterface<RepositoryInterface<T, std::string, std::unordered_map<std::string, T>>>
{
private:
	FileManager m_file;
	std::function<nlohmann::json (const T&)> m_itemParser;
public:
	JsonWriter(const std::string& filename, std::function<nlohmann::json (const T&)> parser);
	void Write(const RepositoryInterface<T, std::string, std::unordered_map<std::string, T>>& input) override final;
};

template <typename T>
JsonWriter<T>::JsonWriter(const std::string& filename, std::function<nlohmann::json (const T&)> parser)
	:m_file { filename, ".json" }, m_itemParser { parser } {};

template<typename T>
void JsonWriter<T>::Write(const RepositoryInterface<T, std::string, std::unordered_map<std::string, T>>& input)
{
	// Create an Array
	nlohmann::json json = nlohmann::json::array();

	input.IterateOver([&json, this](const T& item) -> void{
		json.push_back(m_itemParser(item));
	});

	// Write to the file
	m_file.Write([&json](std::ofstream& stream) -> void {
		// Use the nlohmann library to spit a json string out to the file
		stream << json.dump(4);
	});
}
