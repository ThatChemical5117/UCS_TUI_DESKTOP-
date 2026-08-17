#include <Core/Utils/Input.h>

#include <iostream>
#include <limits>

template <>
int Input::getInput()
{
	int userInt;
	std::cin >> userInt;

	while(!std::cin)
	{
		std::cout << "Invalid input\n Please enter an integer value\n";
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	};

	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	return userInt;
};

template<>
std::string Input::getInput()
{
	std::string userInput;
	getline(std::cin, userInput);

	return userInput;
};
