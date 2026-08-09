#include "Factory/JsonProductFactory.h"
#include <Impl/TerminalApplication.h>
#include <Impl/JsonReader.h>
#include <Impl/JsonWriter.h>
#include <Factory/JsonProductFactory.h>
#include <Factory/JsonOrderFactory.h>
#include <Interface/ReadInterface.h>
#include <Utils.h>

TerminalApplication::TerminalApplication()
{
	m_productRepo = { new JsonReader<Product>{"Products.json", JsonProductFactory::FromJson} };
	m_orderRepo = { new JsonReader<Order>{"Orders.json", JsonOrderFactory::FromJson} };
}

void TerminalApplication::Start()
{
	int userInput;
	
	do {
		Utilities::DisplayMenu();
		userInput = Utilities::getInput<int>();

		switch(userInput)
		{
			case 1:
				Utilities::ListProducts(m_productRepo.Get()); // List all products
				break;
			case 2:
				Utilities::ListOrders(m_orderRepo.Get());
				break;
			case 3:
				Utilities::AddProduct(m_productRepo);// Add product
				break;
			case 4:
				Utilities::AddOrder(m_orderRepo); // Add order
				break;
			case 5:
				Utilities::Remove<Product>(m_productRepo, "Product"); // remove product
				break;
			case 6:
				Utilities::Remove<Order>(m_orderRepo, "Order"); // remove order
				break;
			case 7:
				Utilities::UpdateProduct(m_productRepo);
				break;
			case 8:
				Utilities::UpdateOrder(m_orderRepo);
				break;
		};

	} while(userInput != 9);
};


TerminalApplication::~TerminalApplication()
{
	JsonWriter<Product> productWriter{"Products.json", JsonProductFactory::ToJson};
	JsonWriter<Order> orderWriter {"Orders.json", JsonOrderFactory::ToJson};

	productWriter.Write(m_productRepo.Get());
	orderWriter.Write(m_orderRepo.Get());
};
