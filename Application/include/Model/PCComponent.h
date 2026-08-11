#pragma once

#include <Model/Currency.h>

#include <ostream>
#include <string>

class PCComponent {
public:
	PCComponent(int, std::string, std::string, std::string, std::string);
	PCComponent();
	
	// Accessors
	int getId() const;
	std::string getName() const;
	std::string getComponentCode() const;
	std::string getDescription() const;
	std::string getPrice() const;

	//Mutators
	void setId(int);
	void setName(std::string&);
	void setComponentCode(std::string&);
	void setDescription(std::string&);
	void setPrice(std::string&);

private:
	int m_id;
	std::string m_name;
	std::string m_componentCode;
	std::string m_description;
	Currency m_price;
};

bool operator==(const PCComponent& a, const PCComponent& b);
std::ostream& operator<<(std::ostream& stream, const PCComponent& component);

