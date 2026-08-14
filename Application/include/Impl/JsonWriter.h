#pragma once
#include <fstream>
#include <unordered_map>

// From core
#include <Core/Interface/WriteInterface.h>
#include <Core/FileManager.h>

#include <nlohmann/json.hpp>

template <typename T>
class JsonWriter : public WriteInterface<std::unordered_map<std::string, T>>
{
private:
	FileManager m_file;
	std::function<nlohmann::json (const T&)> m_itemParser;
public:
	JsonWriter(const std::string& filename, std::function<nlohmann::json (const T&)> parser);
	void Write(const std::unordered_map<std::string, T>& input) const override final;
};

template <typename T>
JsonWriter<T>::JsonWriter(const std::string& filename, std::function<nlohmann::json (const T&)> parser)
	:m_file { filename, ".json" }, m_itemParser { parser } {};

template<typename T>
void JsonWriter<T>::Write(const std::unordered_map<std::string, T>& input) const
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
