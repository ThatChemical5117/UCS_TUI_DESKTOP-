#include <Core/Model/Currency.h>
#include <sstream>
#include <vector>


std::vector<std::string> splitWithDelimiter(const std::string &string, const char delimiter);

Currency::Currency()
	: m_amount { "0.00" }
{}

Currency::Currency(const std::string& amount)
{
	setAmount(amount);
}

std::string Currency::getAmount() const
{
	return m_amount;
}

void Currency::setAmount(const std::string& amount) {
	m_amount = amount;
}

std::vector<std::string> splitWithDelimiter(const std::string &string, const char delimiter)
{

	// The line as a vector of strings
	std::vector<std::string> splitLine;
	std::stringstream stream(string); // string stream
	std::string substr; // substr

	while (getline(stream, substr, delimiter))
	{
		// Find non-white space
		if (substr.find_first_not_of(" \t\n\v\f\r") != std::string::npos && !substr.empty())
		{
			if (substr.find('\r') != std::string::npos) // delete while space
			{
				substr.erase(substr.find('\r'));
			}

			// Add substring to line
			splitLine.push_back(substr);
		}
	}

	// return the line as a split vector
	return splitLine;
};


