#pragma once

/* Basic read interface provides 
 * Read() function
 */

#include <unordered_map>
#include <string>

template<typename T>
class ReadInterface
{
public:
	ReadInterface() = default;
	
	virtual std::unordered_map<std::string, T> Read() = 0;

	virtual ~ReadInterface() = default;
};
