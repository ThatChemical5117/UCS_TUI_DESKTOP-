#pragma once

#include "Core/Interface/RepositoryInterface.h"
#include <string>

template <typename T>
class ComponentRepository: public RepositoryInterface<T, std::string, std::unordered_map<std::string, T>>
{
public:
	// Initialize Repository using a Read Interface
	ComponentRepository(ReadInterface<std::unordered_map<std::string, T>>* interface);
	ComponentRepository();

	// Repo actions
	void AddItem(const T&& item) override final;
	std::optional<T> GetItem(const std::string& code) const override final; 
	void UpdateItem(const T&& item) override final;
	void RemoveItem(const std::string& code) override final;

	bool isItem(const std::string& code) const override final;
	void IterateOver(std::function<void (const T& item)> iteratorStrategy) const override final;
	void IterateOver(std::function<void (T& item)> iteratorStrategy) override final;
};

// Implementation
template<typename T>
ComponentRepository<T>::ComponentRepository(ReadInterface<std::unordered_map<std::string, T>>* interface)
	: RepositoryInterface<T, std::string, std::unordered_map<std::string, T>> { interface } {};

template<typename T>
ComponentRepository<T>::ComponentRepository() = default;

template <typename T>
void ComponentRepository<T>::AddItem(const T&& item)
{
	if (isItem(item.getComponentCode()))
		return;
	
	this->m_data.emplace(item.getComponentCode(), item);
}

template<typename T>
std::optional<T> ComponentRepository<T>::GetItem(const std::string& code) const
{
	if (isItem(code))
		return this->m_data.at(code);
	return {};
}

template<typename T>
void ComponentRepository<T>::RemoveItem(const std::string& code)
{
	if (!isItem(code))
		return;

	this->m_data.erase(code);
};

template<typename T>
void ComponentRepository<T>::UpdateItem(const T&& item)
{
	if (!isItem(item.getComponentCode()))
		return;

	this->m_data.at(item.getComponentCode()) = item;
};

template<typename T>
bool ComponentRepository<T>::isItem(const std::string& code) const
{
	return this->m_data.count(code) != 0;
};

template <typename T>
void ComponentRepository<T>::IterateOver(std::function<void (const T& item)> iteratorStrategy) const
{
	for (const auto& [ key, item]: this->m_data)
	{
		iteratorStrategy(item);
	}
}

template<typename T>
void ComponentRepository<T>::IterateOver(std::function<void (T& item)> iteratorStrategy)
{
	for (auto& [key, item]: this->m_data)
	{
		iteratorStrategy(item);
	}
};
