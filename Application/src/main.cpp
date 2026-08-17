#include <Core/Model/PCComponent.h>

#include "Factory/PCComponentFactory.h"
#include "Impl/JsonReader.h"
#include "Impl/ComponentRepository.h"

#include "Factory/ProductFactory.h"

#include <iostream>

#include <string>

// Main
int main()
{

	JsonReader<PCComponent> reader = { "res/components.json", PCComponentFactory::FromJson};
	JsonReader<Product> productReader = { "res/Products.json", ProductFactory::FromJson};

	ComponentRepository<PCComponent> repo = { &reader };
	ComponentRepository<Product> productRepo = { &productReader };
	
	// Validate the product repo
	productRepo.IterateOver([&repo](const Product& product) -> void {
		for (const std::string& code: product.getComponents())
		{
			if (!repo.isItem(code))
			{
				std::cout << "Component: " << code << " is not valid\n";
				std::cout << "Found in: " << product.getComponentCode() << std::endl;
			}
		}
	});

	//std::function<void (const PCComponent &)> iteratorStrategy);
	repo.IterateOver([](const PCComponent& component) -> void {
		std::cout << component << std::endl;
	});

	productRepo.IterateOver([]( const Product& product) -> void {
		std::cout << product << std::endl;
	});
}
