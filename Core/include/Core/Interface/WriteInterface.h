#pragma once

/* Basic Write interface provides 
 * Write(const std::unordered_map<std::string, T>& input) = 0;
*/

template<typename Structure>
class WriteInterface
{
public:
	WriteInterface() = default;
	virtual void Write(const Structure& input) const= 0;

	virtual ~WriteInterface() = default;
};
