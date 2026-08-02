#include <Factory/ProductFactory.h>
#define BOOST_TEST_MODULE ProductFactoryTest
#include <boost/test/unit_test.hpp>

std::optional<Product> createValidProduct()
{
	return ProductFactory::FromString({"1231", "unknown", "this is unknown", "2332.00", "12", "entry"});
};

std::optional<Product> createInvalidProduct()
{
	return ProductFactory::FromString({""});
}


BOOST_AUTO_TEST_CASE(ProductFactoryTest)
{
	BOOST_TEST(ProductFactory::FromString({"1231", "unknown", "this is unknown", "2332.00", "12", "entry"}).has_value());
	BOOST_TEST(!ProductFactory::FromString({""}).has_value());
};
