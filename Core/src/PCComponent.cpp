#include <Core/Model/PCComponent.h>

PCComponent::PCComponent()
	: m_id { -1 }, m_name { "" }, m_componentCode {""}, m_description { "" }, m_price {"0.00"}
{}

PCComponent::PCComponent(int id, const std::string& name, const std::string& componentCode, const std::string& description, const std::string& price)
	: m_id { id }, m_name { name }, m_componentCode { componentCode }, m_description { description }, m_price { price }
{};

// Accessors
int PCComponent::getId() const { return m_id; };
std::string PCComponent::getName() const { return m_name; };
std::string PCComponent::getComponentCode() const { return m_componentCode; };
std::string PCComponent::getDescription() const { return m_description; };
std::string PCComponent::getPrice() const { return m_price.getAmount(); };

// Mutators
void PCComponent::setId(int id) { m_id = id; };
void PCComponent::setName(const std::string& name) { m_name = name; };
void PCComponent::setComponentCode(const std::string& code) { m_componentCode = code; };
void PCComponent::setDescription(const std::string& description) { m_description = description; };
void PCComponent::setPrice(const std::string& price) { m_price.setAmount(price); }

bool operator==(const PCComponent& a, const PCComponent& b)
{

	if (a.getComponentCode().compare(b.getComponentCode()) == 0)
		return true;

	return false;
}

std::ostream& operator<<(std::ostream& stream, const PCComponent& component) {
	
	stream << "ID: " << component.getId();
	stream << "\tName: " << component.getName();
	stream << "\tCode: " << component.getComponentCode();
	stream << "\tDescription: " << component.getDescription();
	stream << "\tPrice: " << component.getPrice();

	return stream;
}

