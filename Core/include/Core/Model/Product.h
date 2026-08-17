#pragma once

#include <Core/Model/PCComponent.h>
#include <string>
#include <vector>

#include <iostream>

class Product: public PCComponent
{
private:
	enum class Category
	{
		ENTRY,
		INTERMEDIATE,
		ADVANCED,
		ULTIMATE,
		CATEGORY_MAX
	};

	const static std::string categoryStrings [static_cast<int>(Product::Category::CATEGORY_MAX)];
public:
	static std::string CategoryToString(Product::Category category);
	static Product::Category CategoryFromString(std::string str);
public:
	Product(int id, const std::string& name, const std::string& component_code, const std::string& description, const std::string& price, int stockCount, const std::string& category);
	Product();

	// Accessors
	int getStockCount() const;
	std::string getCategory() const;

	// Mutators
	void setStockCount(int stock);
	void setCategory(const std::string& category);

	void AddComponent(const std::string& code);
	void RemoveComponent(const std::string& code);
	
	const std::vector<std::string>& getComponents() const;

private:
	int m_stockCount;
	Category m_category;

	std::vector<std::string> m_components;
};

std::ostream& operator<<(std::ostream& stream, const Product& product);
bool operator==(const Product& a, const Product& b);

