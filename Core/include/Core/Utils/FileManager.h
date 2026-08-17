#pragma once
#include <fstream>
#include <string>
#include <functional>

class FileManager
{
private:
	std::string m_filename;
	bool m_isValid;

	// Streams
	std::ifstream* m_inStream;
	std::ofstream* m_outStream;
public:
	FileManager(const std::string filename, const std::string extension = ".txt");

	void Read(std::function<void (std::ifstream&)> parser);
 	void Write(std::function<void (std::ofstream&)> parser, const std::ofstream::openmode mode = std::ofstream::trunc);

	~FileManager();
private:
	bool CheckIfValid(std::string extension) const noexcept;
};

