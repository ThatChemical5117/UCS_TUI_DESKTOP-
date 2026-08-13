#include <Core/Model/Product.h>
// string representation of product category
const std::string Product::categoryStrings[static_cast<int>(Product::Category::CATEGORY_MAX)] = { "entry", "intermediate","advanced", "ultimate" };

// Product constructor
Product::Product(int id, const std::string& name, const std::string& code, const std::string& description, const std::string& price, int stockCount, const std::string& category)
	: PCComponent{id, name, code, description, price}, m_stockCount { stockCount }, m_category { Product::Category::CATEGORY_MAX }
{
	setCategory(category);
}

// Product default constructor (Null - invalid object)
Product::Product()
	: PCComponent{}, m_stockCount {-1}, m_category{ Product::Category::CATEGORY_MAX }
{};

// Static memeber function
std::string Product::CategoryToString(Product::Category category)
{
	return categoryStrings[static_cast<int>(category)];
};

// convert string to product category enum
Product::Category Product::CategoryFromString(std::string str)
{
	for (unsigned int i = 0; i < static_cast<int>(Category::CATEGORY_MAX); i++)
	{
		if (str.compare(categoryStrings[i]) == 0)
			return static_cast<Category>(i);
	}

	return Product::Category::CATEGORY_MAX; // return this as the error value
}

// Mutators 
int Product::getStockCount() const { return m_stockCount; }
std::string Product::getCategory() const { return Product::CategoryToString(m_category); };

void Product::setStockCount(int stock) { m_stockCount = stock; };
void Product::setCategory(const std::string& category) { m_category = Product::CategoryFromString(category); };

void Product::AddComponent(const std::string& code) {
	m_components.push_back(code);
}

void Product::RemoveComponent(const std::string& code) {
	for (unsigned int i = 0; i < m_components.size(); i++) {
		if (code.compare(m_components[i]) == 0)
		{
			m_components.erase(m_components.begin() + i);
		};
	}
}

const std::vector<std::string>& Product::getComponents() const
{
	return m_components;
};


std::ostream& operator<<(std::ostream& stream, const Product& product)
{
	stream << "Id: " <<  product.getId() << "\t";
	stream << "Code: " << product.getComponentCode() << "\t";
	stream << "Name: " << product.getName() << "\t";
	stream << "Description: " << product.getDescription() << "\t";
	stream << "Price: " << product.getPrice() << "\t";
	stream << "Stock: " << product.getStockCount() << "\t";
	stream << "Category: " << product.getCategory() << "\n";


	stream << "[ ";
	for (const std::string& str: product.getComponents())
	{
		std::cout << str << ", ";
	};

	stream << " ]";
	return stream;
};


bool operator==(const Product& a, const Product& b)
{
	return a.getComponentCode().compare(b.getComponentCode()) == 0;
};

