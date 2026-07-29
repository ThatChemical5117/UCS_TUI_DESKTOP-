#include "../../Application/include/Factory/ProductFactory.h"
#define BOOST_TEST_MODULE ProductFactoryTest
#include <boost/test/unit_test.hpp>

std::optional<Product> createValidProduct()
{
	return ProductFactory::FromString({"", "", "", "", "", ""});
};

std::optional<Product> createInvalidProduct()
{
	return ProductFactory::FromString({""});
}


BOOST_AUTO_TEST_CASE(ProductFactoryTest)
{
	BOOST_TEST(createValidProduct().has_value());
	BOOST_TEST(createInvalidProduct().has_value());
};
