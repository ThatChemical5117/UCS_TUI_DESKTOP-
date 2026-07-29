#pragma once

#include <unordered_map>

template<typename T>
class ReadInterface
{
public:
	ReadInterface() = default;
	
	virtual std::unordered_map<int, T> Read() = 0;

	virtual ~ReadInterface() = default;
};
