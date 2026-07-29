#include <Factory/ProductFactory.h>
#include <sstream>

// Factory method to make an Item (Product) from a line (From csv)
std::optional<Product> ProductFactory::FromString(const std::vector<std::string>& line)
{
	if (line.size() < 6)
		return {};

	int key = std::stoi(line.at(0));

	return {{ key, line[1], line[2], line[3], std::stoi(line[4]), Product::CategoryFromString(line[5]) }};
};

// Factory method to make a string from an item (Product)
std::string ProductFactory::ToString(const Product& product)
{
	std::stringstream stream;
	stream << product.getId() << "," << product.getName() << "," << product.getDescription() << "," << product.getPrice() << "," << product.getStockCount() << "," << Product::CategoryToString(product.getCategory());

	return stream.str();
};
