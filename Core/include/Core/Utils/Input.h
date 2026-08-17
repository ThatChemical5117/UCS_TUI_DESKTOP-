#pragma once

#include <string>
#include "Core/Model/Product.h"

class Input
{
public:

	template <typename T>
	static T getInput() = delete;
private:
	Input() = default;
};
