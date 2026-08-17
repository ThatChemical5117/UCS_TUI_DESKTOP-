#pragma once

/* Basic read interface provides 
 * Read() function
 * Structure typename is the type that acts as the container
 */

template<typename Structure>
class ReadInterface
{
public:
	ReadInterface() = default;
	
	virtual Structure Read()= 0;

	virtual ~ReadInterface() = default;
};
