#pragma once

#include <string>

class Currency
{
public:
	Currency();
	Currency(std::string);
	
	// Accessors
	std::string getAmount() const;

	// Mutators
	void setAmount(std::string);
private:
	unsigned int dollar;
	unsigned int dimes;
	unsigned int pennies;
};
