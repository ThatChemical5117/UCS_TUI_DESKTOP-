#include <Core/Model/PCComponent.h>

#include "Factory/PCComponentFactory.h"
#include "Impl/ComponentRepository.h"
#include "Impl/JsonReader.h"

#include <iostream>

#include <string>

// Main
int main()
{
	JsonReader<PCComponent> reader = { "res/components.json", PCComponentFactory::FromJson};

	ComponentRepository<PCComponent> repo = { &reader };

	//std::function<void (const PCComponent &)> iteratorStrategy);
	repo.IterateOver([](const PCComponent& component) -> void {
		std::cout << component << std::endl;
	});

}
