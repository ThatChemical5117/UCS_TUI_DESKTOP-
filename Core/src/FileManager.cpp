#include <Core/Utils/FileManager.h>
#include <filesystem>
#include <iostream>

// Constructor - immediately check if the file exists, is not a directory, and is the right extension
FileManager::FileManager(const std::string filename, const std::string extension)
	:m_filename { filename }, m_isValid { false }, m_inStream { nullptr }, m_outStream { nullptr }
{
	m_isValid = CheckIfValid(extension);
}

// Read from file open a file stream and use the provided parser argument
// to parse the file
void FileManager::Read(std::function<void (std::ifstream&)> parser)
{
	m_inStream = new std::ifstream {m_filename};

	if (!m_inStream->is_open())
	{
		std::cout << "Can not open file: " << m_filename << std::endl;
		return;
	}

	if (!m_isValid)	
		return;

	// Run consumer provided parser
	parser(*m_inStream);

	// Delete the stream when done
	delete m_inStream;
	
	// Set to nullptr to prevent bad accesses
	m_inStream = nullptr;
}

// Write to file - open a file stream use provided parser
// and mode to write
void FileManager::Write(std::function<void (std::ofstream&)> parser, const std::ofstream::openmode mode)
{
	m_outStream = new std::ofstream{m_filename, mode};

	if (!m_outStream->is_open())
	{
		std::cout << "Cannot open file: " << m_filename << std::endl;
		return;
	}

	if (!m_isValid)
		return;

	parser(*m_outStream);

	// Resource clean up
	delete m_outStream;
	m_outStream = nullptr;
};


// Run pre-checks to make sure the file exists before attempting to open it
// with fstream objects
bool FileManager::CheckIfValid(std::string extension) const noexcept {
	using namespace std;

	filesystem::path path = filesystem::current_path();

	path.append(m_filename);

	if (!filesystem::exists(path)) {
		std::cout << "Can not open: " << m_filename << "\nNo file found" << std::endl;
		return false;
	}

	if (filesystem::is_directory(path))
	{
		std::cout << "Can not open: " << m_filename << "\nNot a file" << std::endl;
		return false;
	}

	if (path.extension() != extension)
	{
		std::cout << "Invalid file format: " << path.extension() << std::endl;
		std::cout << "Expected " << extension << std::endl;

		return false;
	}


	return true;
};

// Default destructor
FileManager::~FileManager() = default;
