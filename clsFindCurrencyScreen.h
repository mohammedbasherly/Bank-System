#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency Currency)
	{
		cout << "\nCurrency Card:";
		cout << "\n----------------";
		cout << "\nCountry : " << Currency.Country();
		cout << "\nCode    : " << Currency.CurrencyCode();
		cout << "\nName    : " << Currency.CurrencyName();
		cout << "\nRate(1$): " << Currency.Rate();
		cout << "\n----------------\n";
	}

	static void _ShowResults(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency is Found.\n";
			_PrintCurrencyCard(Currency);
		}
		else
		{
			cout << "\nCurrency is not Found.\n";
		}
	}

public:
	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\tFind Currency Screen");

		cout << "\nFind by: [1] Code OR [2] Country? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 2);

		string SearchInput = "";
		clsCurrency Currency = clsCurrency::GetEmptyCurrencyObject();

		if (Choice == 1)
		{
			SearchInput = clsInputValidate::ReadString("\nEnter Currency Code: ");
			Currency = clsCurrency::FindByCode(SearchInput);
		}
		else
		{
			SearchInput = clsInputValidate::ReadString("\nEnter Country Name: ");
			Currency = clsCurrency::FindByCountry(SearchInput);
		}

		_ShowResults(Currency);

	}

};

