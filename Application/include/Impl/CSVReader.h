#pragma once
/* Author: ThatChemical
 * CSVReader is a class responsible for reading a CSV file
 * The consumer of this class must provide a file name and a parser
 * to properly convert the lines from the CSV into an object of type T
 */

#include <functional>
#include <optional>
#include <unordered_map>

// Custom application includes
#include <Interface/ReadInterface.h>
#include <Interface/FileManager.h>
#include <Utils.h>

// CSVReader implements ReadInterface and is also a template class
template<class T>
class CSVReader: public ReadInterface<T>
{
private:
	FileManager m_file;
	std::function<std::optional<T> (const std::vector<std::string>&)> m_lineParser;
public:
	// Construct a new file manger, take in a new factory function
	CSVReader(const std::string& filename, std::function<std::optional<T> (const std::vector<std::string>&)> lineParser);

	// Override the Read method from ReadInterface
	std::unordered_map<int, T> Read() override final;
};


// ====================================================================================
// ========================== Class implementation ====================================
// ====================================================================================
// ====================================================================================
template <class T>
CSVReader<T>::CSVReader(const std::string& filename, std::function<std::optional<T> (const std::vector<std::string>&)> lineParser): m_file { filename, ".csv" }, m_lineParser { lineParser } {};

template <class T>
std::unordered_map<int, T> CSVReader<T>::Read()
{
	// data structure that is being used
	std::unordered_map<int, T> storage;

	// Using the file manager - ask it to use the lambda expression to read the file
	m_file.Read([&storage, this](std::ifstream& stream) -> void {
		// create a string to store lines
		std::string line;
		while(getline(stream, line)) // loop through file
		{
			// Get the result from the line parser this is either empty or a valid T
			std::optional<T> result = m_lineParser(Utilities::splitWithDelimiter(line, ','));

			// Emplace the result if there is a value present
			if (result.has_value())
				storage.emplace(result.value().getId(), result.value());
		};

	});
		
	// return data 
	return storage;
};

