#pragma once
#include <unordered_map>
#include <iostream>

#include <Interface/ReadInterface.h>

// Template class for manipulating a data source
// Uses a Read-Write interface to read data in and write data out - allows a user to define concrete classes that take in from different data sources
template <typename T>
class RepositoryInterface
{
protected:
	std::unordered_map<int, T> m_data;
public:
	// Constructor - The desired interface is provided by the caller
	// the pointer is managed by the Repository Interface 
	RepositoryInterface(ReadInterface<T>* interface);
	RepositoryInterface();

	// Interface member functions
	virtual void Add(T&& item); // Allows for child classes to override if necessary

	[[nodiscard]] virtual T GetOne(int id);
	[[nodiscard]] virtual std::unordered_map<int, T>& Get();

	// Pure virtual function
	virtual T Update(T&& item);
	virtual T Remove(int id);

	virtual ~RepositoryInterface();
};

// ====================================================================================
// ========================== Class implementation ====================================
// ====================================================================================
// ====================================================================================

template<typename T>
RepositoryInterface<T>::RepositoryInterface(ReadInterface<T>* interface)
{
	if (interface != nullptr)
		m_data = interface->Read();
	else 
		std::cout << "WARNING >> no valid Read-Write Interface available" << std::endl;

		// Free the interface pointer
	delete interface;
};

template<typename T>
RepositoryInterface<T>::RepositoryInterface() = default;

// Interface member functions
template<typename T>
void RepositoryInterface<T>::Add(T&& item) // Allows for child classes to override if necessary
{
	try {
		m_data.at(item.getId());
	} catch (const std::out_of_range& e)
	{
		m_data.emplace(item.getId(), item);
	};
};

template<typename T>
[[nodiscard]] T RepositoryInterface<T>::GetOne(int id)
{
	try {
		T item = m_data.at(id);
		return item;
	} catch (const std::out_of_range& e)
	{
		std::cout << "No items with id: " << id << std::endl;
		return {};
	};
};

template<typename T>
T RepositoryInterface<T>::Remove(int id)
{
	T item = GetOne(id);

	if (item.getId() != -1)
		m_data.erase(id);

	return item;
};

template<typename T>
[[nodiscard]] std::unordered_map<int, T>& RepositoryInterface<T>::Get()
{
	return m_data;
};


template<typename T>
T RepositoryInterface<T>::Update(T&& item)
{
	T existingItem = GetOne(item.getId());
	if (existingItem.getId() == -1 || existingItem == item)
		return {};

	m_data.at(item.getId()) = item;
	return existingItem;
}

template<typename T>
RepositoryInterface<T>::~RepositoryInterface() = default;
