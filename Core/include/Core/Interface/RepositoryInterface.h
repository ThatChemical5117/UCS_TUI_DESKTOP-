#pragma once
#include "Core/Interface/ReadInterface.h"
#include <optional>
#include <functional>

template <typename Type, typename Identifier, typename Structure>
class RepositoryInterface
{
protected:
	RepositoryInterface(ReadInterface<Structure>* interface);
	RepositoryInterface();
public:
	
	// Access and modifiers
	virtual void AddItem(const Type&& item) = 0;
	virtual std::optional<Type> GetItem(const Identifier& id)const = 0;
	virtual void UpdateItem(const Type&& item) = 0;
	virtual void RemoveItem(const Identifier& id) = 0;

	// Access
	virtual bool isItem(const Identifier& id) const = 0;
	virtual void IterateOver(std::function<void (const Type& item)> iteratorStrategy) const = 0;
	virtual void IterateOver(std::function<void (Type& item)> iteratorStrategy) = 0;

	virtual ~RepositoryInterface() = default;
protected:
	Structure m_data;
};

template <typename Type, typename Identifier, typename Structure>
RepositoryInterface<Type, Identifier, Structure>::RepositoryInterface(ReadInterface<Structure>* interface)
{
	if (interface != nullptr) 
		m_data = interface->Read();
};

template <typename Type, typename Identifier, typename Structure>
RepositoryInterface<Type, Identifier, Structure>::RepositoryInterface() = default;
