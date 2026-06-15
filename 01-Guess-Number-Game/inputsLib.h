#pragma once
#include <iostream>
#include <string>
#include <limits>

namespace inputs
{
	inline int ReadPostiveNumber(const std::string& message)
	{
		int Number = 0;

		do
		{
			std::cout << message << std::endl;
			std::cin >> Number;
		} while (Number < 0);

		while (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			std::cout << "Invalid Number, Enter a valid one:" << std::endl;
			std::cin >> Number;
		}

		return Number;
	}

	inline std::string ReadString(const std::string &message)
	{
		std::string Text = "";

		std::cout << message << std::endl;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::getline(std::cin, Text);

		while (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			std::cout << "Invalid Text, Enter a valid one:" << std::endl;
			std::cin >> Text;
		}

		return Text;
	}

	inline int ReadNumber(const std::string& message)
	{
		int Number = 0;

		std::cout << message << std::endl;
		std::cin >> Number;

		while (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			std::cout << "Invalid Number, Enter a valid one:" << std::endl;
			std::cin >> Number;
		}

		return Number;
	}

	inline int ReadNumberInRange(const std::string& message, int min, int max)
	{
		int Number;

		do
		{
			std::cout << message << std::endl;
			std::cin >> Number;

		} while (Number < min || Number > max);

		while (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			std::cout << "Invalid Number, Enter a valid one:" << std::endl;
			std::cin >> Number;
		}

		return Number;
	}

	inline char ReadChar(const std::string& message)
	{
		char Char;

		std::cout << message << std::endl;
		std::cin >> Char;

		while (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			std::cout << "Invalid Character, Enter a valid one:" << std::endl;
			std::cin >> Char;
		}

		return Char;
	}

	inline double ReadDouble(const std::string& message)
	{
		double Number = 0;

		std::cout << message << std::endl;
		std::cin >> Number;

		while (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			std::cout << "Invalid Number, Enter a valid one:" << std::endl;
			std::cin >> Number;
		}

		return Number;
	}

}