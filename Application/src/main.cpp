#include <Impl/JsonReader.h>
#include <Factory/PCComponentFactory.h>
#include <Factory/ProductFactory.h>

#include <Core/Model/PCComponent.h>
#include <Core/Model/Product.h>

// Main
int main()
{
	JsonReader<Product> reader = { "res/Products.json", ProductFactory::FromJson};
}

