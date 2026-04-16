#pragma once

#include <iostream>
#include "E:/Libraries/C++/clsString.h"
#include <vector>
#include <fstream>
#include <string>

using namespace std;

class clsCurrency
{
private:
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;
	enum enMode { EmptyMode = 1, UpdateMode = 2 };
	enMode _Mode;

	static clsCurrency _ConvertLineToCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector<string> vWords = clsString::Split(Line, Seperator);

		return clsCurrency(enMode::UpdateMode, vWords[0], vWords[1], vWords[2], stof(vWords[3]));
	}

	static vector<clsCurrency> _LoadCurrenciesListFromFile()
	{
		vector<clsCurrency> vCurrencies;

		fstream File;
		File.open("Currencies.txt", ios::in);

		if (File.is_open())
		{
			string Line = "";
			while (getline(File, Line))
			{
				vCurrencies.push_back(_ConvertLineToCurrencyObject(Line));
			}

			File.close();
		}

		return vCurrencies;
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

	string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		string Line = "";

		Line += Currency.Country() + Seperator;
		Line += Currency.CurrencyCode() + Seperator;
		Line += Currency.CurrencyName() + Seperator;
		Line += to_string(Currency.Rate());

		return Line;
	}

	void _SaveCurrenciesListToFile(vector<clsCurrency> vCurrencies)
	{
		fstream File;
		File.open("Currencies.txt", ios::out);

		if (File.is_open())
		{
			for (clsCurrency Currency : vCurrencies)
			{
				File << _ConvertCurrencyObjectToLine(Currency) << endl;
			}
			File.close();
		}

	}

	void _Update()
	{
		vector<clsCurrency> vCurrencies = _LoadCurrenciesListFromFile();

		for (clsCurrency& Currency : vCurrencies)
		{
			if (Currency.CurrencyCode() == _CurrencyCode)
			{
				Currency = *this;
				break;
			}
		}
		_SaveCurrenciesListToFile(vCurrencies);
	}

public:
	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	string Country()
	{
		return _Country;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}

	string CurrencyName()
	{
		return _CurrencyName;
	}

	float Rate()
	{
		return _Rate;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UppercaseAllString(Country);

		fstream CurrencisFile;
		CurrencisFile.open("Currencies.txt", ios::in);

		if (CurrencisFile.is_open())
		{
			string Line = "";
			while (getline(CurrencisFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (clsString::UppercaseAllString(Currency.Country()) == Country)
				{
					CurrencisFile.close();
					return Currency;
				}
			}
			CurrencisFile.close();
		}

		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UppercaseAllString(CurrencyCode);

		fstream CurrencisFile;
		CurrencisFile.open("Currencies.txt", ios::in);

		if (CurrencisFile.is_open())
		{
			string Line = "";
			while (getline(CurrencisFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				if (Currency.CurrencyCode() == CurrencyCode)
				{
					CurrencisFile.close();
					return Currency;
				}
			}
			CurrencisFile.close();
		}

		return _GetEmptyCurrencyObject();
	}

	bool UpdateRate(float NewRate)
	{
		if (NewRate <= 0)
			return false;

		_Rate = NewRate;
		_Update();
		return true;
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	static vector<clsCurrency> GetAllCurrencies()
	{
		return _LoadCurrenciesListFromFile();
	}

	static clsCurrency GetEmptyCurrencyObject()
	{
		return _GetEmptyCurrencyObject();
	}

	float ConvertToUSD(float Amount)
	{
		return Amount / _Rate;
	}

	float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
	{
		float AmountInUSD = ConvertToUSD(Amount);
		
		if (Currency2.CurrencyCode() == "USD")
		{
			return AmountInUSD;
		}

		return AmountInUSD * Currency2.Rate();
	}

};

