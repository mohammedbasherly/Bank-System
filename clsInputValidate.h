#pragma once

#include <iostream>
#include <string>
#include "E:/Libraries/C++/clsDate.h"
#include "clsUtil.h"
using namespace std;

class clsInputValidate
{
public:
	static bool IsNumberBetween(int Number, int From, int To)
	{
		return Number >= From && Number <= To;
	}

	static bool IsNumberBetween(short Number, short From, short To)
	{
		return Number >= From && Number <= To;
	}

	static bool IsNumberBetween(float Number, float From, float To)
	{
		return Number >= From && Number <= To;
	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		return Number >= From && Number <= To;
	}

	static bool IsDateBetween(clsDate Date, clsDate Date_From, clsDate Date_To)
	{
		if (clsDate::IsDate1AfterDate2(Date_From, Date_To))
			clsUtil::Swap(Date_From, Date_To);

		if (clsDate::IsDate1BeforeDate2(Date, Date_From))
			return false;

		if (clsDate::IsDate1AfterDate2(Date, Date_To))
			return false;

		return true;
	}

	static int ReadIntNumber(string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		int Number = 0;

		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}

		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		int Number = ReadIntNumber();
		
		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}

		return Number;
	}

	static double ReadDoubleNumber(string Message = "", string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		double Number = 0;

		cout << Message;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}

		return Number;
	}

	static double ReadDoubleNumberBetween(double From, double To, string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		double Number = ReadDoubleNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadDoubleNumber();
		}
		return Number;
	}

	static float ReadFloatNumber(string Message = "", string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		float Number = 0;

		cout << Message;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}

		return Number;
	}

	static float ReadFloatNumberBetween(float From, float To, string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		float Number = ReadFloatNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadFloatNumber();
		}
		return Number;
	}

	static bool IsValidDate(clsDate Date)
	{
		return clsDate::IsValidDate(Date);
	}

	static string ReadString(string Message = "")
	{
		string S = "";
		cout << Message;
		getline(cin >> ws, S);
		return S;
	}

	static short ReadShortNumber(string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		short Number = 0;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "Invalid Input, Please Enter Again: ")
	{
		short Number = ReadShortNumber();
		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadShortNumber();
		}
		return Number;
	}

};

