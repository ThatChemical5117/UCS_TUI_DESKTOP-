#pragma once
/* Basic currency class represents 
 * the USD to high accuracy
 */
#include <string>

class Currency
{
public:
	Currency();
	Currency(const std::string& amount);
	
	// Accessors
	std::string getAmount() const;

	// Mutators
	void setAmount(const std::string&);
private:
	std::string m_amount;

};
