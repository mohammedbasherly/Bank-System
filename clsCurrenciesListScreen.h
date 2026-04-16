#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include <vector>

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
private:
	static void _PrintCurrencyLine(clsCurrency Currency)
	{
		cout << setw(8) << left << "" << "| " << left << setw(28) << Currency.Country();
		cout << "| " << left << setw(5) << Currency.CurrencyCode();
		cout << "| " << left << setw(40) << Currency.CurrencyName();
		cout << "| " << left << setw(6) << Currency.Rate();
	}
	
public:
	static void ShowCurrenciesListScreen()
	{
		vector<clsCurrency> vCurrencies = clsCurrency::GetAllCurrencies();

		string Title = "\tCurrencies List Screen";
		string SubTitle = "\t   (" + to_string(vCurrencies.size()) + ") Currency.";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(28) << "Country";
		cout << "| " << left << setw(5) << "Code";
		cout << "| " << left << setw(40) << "Name";
		cout << "| " << left << setw(6) << "Rate/(1$)";
		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;
		
		if (!vCurrencies.empty())
		{
			for (clsCurrency Currency : vCurrencies)
			{
				_PrintCurrencyLine(Currency);
				cout << endl;
			}
		}
		else
		{
			cout << "\nThe System has no Currencies yet.";
		}

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;
	}


};

