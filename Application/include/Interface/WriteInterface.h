#pragma once

#include <unordered_map>

template<typename T>
class WriteInterface
{
public:
	WriteInterface() = default;
	virtual void Write(const std::unordered_map<int, T>& input) = 0;

	virtual ~WriteInterface() = default;
};
