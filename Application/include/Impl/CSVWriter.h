#pragma once

#include <Interface/WriteInterface.h>
#include <Interface/FileManager.h>

template<typename T>
class CSVWriter: public WriteInterface<T>
{
private:
	FileManager m_file;
	std::function<std::string(const T&)> m_itemParser;
public:

	CSVWriter(const std::string& filename, std::function<std::string(const T&)> parser)
		: m_file { filename, ".csv" }, m_itemParser { parser }
	{};
	
	void Write(const std::unordered_map<int, T>& input) override final
	{
		m_file.Write([&input, this](std::ofstream& stream) -> void {
			for (const auto& [key, item]: input)
			{
				stream << m_itemParser(item) << "\n";	
			}
		});
	};
};
