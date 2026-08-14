#pragma once

/* Basic read interface provides 
 * Read() function
 */

template<typename Structure>
class ReadInterface
{
public:
	ReadInterface() = default;
	
	virtual Structure Read()= 0;

	virtual ~ReadInterface() = default;
};
