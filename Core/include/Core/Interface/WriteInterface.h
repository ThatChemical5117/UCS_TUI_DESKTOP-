#pragma once

/* Basic Write interface provides 
 * Write(const std::unordered_map<std::string, T>& input) = 0;
*/

#include <unordered_map>
#include <string>

template<typename T>
class WriteInterface
{
public:
	WriteInterface() = default;
	virtual void Write(const std::unordered_map<std::string, T>& input) = 0;

	virtual ~WriteInterface() = default;
};
