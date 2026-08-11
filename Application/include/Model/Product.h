#pragma once

#include <Model/PCComponent.h>

#include <string>
#include <vector>

class Product: public PCComponent
{
public:
	enum class Category
	{
		ENTRY,
		INTERMEDIATE,
		ADVANCED,
		ULTIMATE,
		CATEGORY_MAX
	};

	const static std::string categoryStrings [static_cast<int>(Product::Category::CATEGORY_MAX)];
	static std::string_view CategoryToString(Product::Category category);
	static Product::Category CategoryFromString(std::string str);

public:
	Product(int, std::string, std::string, std::string, int, Category);
	Product();

	// Accessors
	int getStockCount() const;
	Category getCategory() const;

	// Mutators
	void setStockCount(int stock);
	void setCategory(Category category);

	void AddComponent(const PCComponent&);
	void RemoveComponent(const PCComponent&);
private:
	int m_stockCount;
	Category m_category;

	std::vector<PCComponent*> m_components;
};
