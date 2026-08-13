#pragma once
/* Repository interface provides a way to safely minipulate a unordered_map
 * and load it using a ReadInterface pointer.
 *
 * Repository interface doesn't own the read interface pointer and should not delete it
 */
#include <unordered_map>
#include <Core/Interface/ReadInterface.h>

// Template class for manipulating a data source
// Uses a Read-Write interface to read data in and write data out - allows a user to define concrete classes that take in from different data sources
template <typename T>
class RepositoryInterface
{
protected:
	std::unordered_map<std::string, T> m_data;
public:
	// Constructor - The desired interface is provided by the caller
	// the pointer is managed by the Repository Interface 
	RepositoryInterface(const ReadInterface<T>& interface);
	RepositoryInterface();

	// Interface member functions
	virtual void AddItem(T&& item); // Allows for child classes to override if necessary

	virtual T GetItem(const std::string& code);
	virtual const std::unordered_map<std::string, T>& Get() const;

	// Pure virtual function
	virtual void UpdateItem(T&& item);
	virtual void RemoveItem(const std::string& code);
	bool isItem(const std::string& code);

	virtual ~RepositoryInterface();
};

// ====================================================================================
// ========================== Class implementation ====================================
// ====================================================================================
// ====================================================================================

template<typename T>
RepositoryInterface<T>::RepositoryInterface(const ReadInterface<T>& interface)
{
	m_data = interface.Read();

	// Free the interface pointer: EDIT do not delete this. Ownership still belongs
	// to the calling class
	//delete interface;
};

template<typename T>
RepositoryInterface<T>::RepositoryInterface() = default;

// Interface member functions
template<typename T>
void RepositoryInterface<T>::AddItem(T&& item) // Allows for child classes to override if necessary
{
	if (isItem(item.getComponentCode()))
		return;

	m_data.emplace(item.getComponentCode(), item);
};

template<typename T>
T RepositoryInterface<T>::GetItem(const std::string& code)
{
	if (isItem(code))
		return m_data.at(code);
	return {};
};

template<typename T>
void RepositoryInterface<T>::RemoveItem(const std::string& code)
{
	if (!isItem(code))
		return;

	m_data.erase(code);
};

template<typename T>
[[nodiscard]] const std::unordered_map<std::string, T>& RepositoryInterface<T>::Get() const
{
	return m_data;
};


template<typename T>
void RepositoryInterface<T>::UpdateItem(T&& item)
{
	if(!isItem(item.getComponentCode()))
		return;
	
	m_data.at(item.getComponentCode()) = item;
}

template<typename T>
bool RepositoryInterface<T>::isItem(const std::string& code) {
	if (m_data.find(code) != m_data.end())
		return true;

	return false;
}

template<typename T>
RepositoryInterface<T>::~RepositoryInterface() = default;
