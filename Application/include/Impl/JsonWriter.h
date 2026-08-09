#pragma once

#include <fstream>
#include <nlohmann/json.hpp>

#include <Interface/WriteInterface.h>
#include <Interface/FileManager.h>
#include <unordered_map>


template <typename T>
class JsonWriter : public WriteInterface<T>
{
private:
	FileManager m_file;
	std::function<nlohmann::json (const T&)> m_itemParser;
public:
	JsonWriter(const std::string& filename, std::function<nlohmann::json (const T&)> parser);
	void Write(const std::unordered_map<int, T>& input) override final;
};

template <typename T>
JsonWriter<T>::JsonWriter(const std::string& filename, std::function<nlohmann::json (const T&)> parser)
	:m_file { filename, ".json" }, m_itemParser { parser } {};

template<typename T>
void JsonWriter<T>::Write(const std::unordered_map<int, T>& input) 
{
	nlohmann::json json = nlohmann::json::array();

	for (const auto& [key, item]: input)
	{
		json.push_back(m_itemParser(item));	
	};

	m_file.Write([&json](std::ofstream& stream) -> void {
		// Use the nlohmann library to spit a json string out to the file
		stream << json.dump(4);
	});
}
