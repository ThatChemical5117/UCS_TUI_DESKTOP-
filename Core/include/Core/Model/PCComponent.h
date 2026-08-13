#pragma once

/* PCComponent data representation
 * Holds information relating to a PC component like CPU, GPU, RAM, Motherboard, etc ...
*/

#include <Core/Model/Currency.h>

#include <ostream>
#include <string>

class PCComponent {
public:
	PCComponent(int id, const std::string& name, const std::string& code, const std::string& description, const std::string& price);
	PCComponent();
	
	// Accessors
	int getId() const;
	std::string getName() const;
	std::string getComponentCode() const;
	std::string getDescription() const;
	std::string getPrice() const;

	//Mutators
	void setId(int);
	void setName(const std::string&);
	void setComponentCode(const std::string&);
	void setDescription(const std::string&);
	void setPrice(const std::string&);

private:
	int m_id;
	std::string m_name;
	std::string m_componentCode;
	std::string m_description;
	Currency m_price;
};

bool operator==(const PCComponent& a, const PCComponent& b);
std::ostream& operator<<(std::ostream& stream, const PCComponent& component);

