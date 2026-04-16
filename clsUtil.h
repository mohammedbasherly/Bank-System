#pragma once

#include <iostream>
#include <random>
#include "E:/Libraries/C++/clsDate.h"
using namespace std;

class clsUtil
{
public:
	enum enCharType { SmallLetter = 1, CapitalLetter = 2, Digit = 3, MixChars = 4 };

	static void Srand()
	{
		srand((unsigned)time(NULL));
	}

	static int GetRandomNumber(int From, int To)
	{
		return rand() % (To - From + 1) + From;
	}

	static char GetRandomCharacter(enCharType CharType)
	{
		if (CharType == MixChars)
		{
			CharType = (enCharType)GetRandomNumber(1, 3);
		}

		switch (CharType)
		{
		case SmallLetter:
		{
			return (char)GetRandomNumber(97, 122);
		}
		case CapitalLetter:
		{
			return (char)GetRandomNumber(65, 90);
		}
		case Digit:
		{
			return (char)GetRandomNumber(48, 57);
		}
		default:
		{
			return ' ';
		}
		}
	}

	static string GenerateWord(enCharType CharType, short Length)
	{
		string Word = "";
		for (short i = 0; i < Length; i++)
		{
			Word += GetRandomCharacter(CharType);
		}
		return Word;
	}

	static string GenerateKey(enCharType CharType = CapitalLetter)
	{
		string Key = "";
		Key += GenerateWord(CharType, 4) + "-";
		Key += GenerateWord(CharType, 4) + "-";
		Key += GenerateWord(CharType, 4) + "-";
		Key += GenerateWord(CharType, 4);
		return Key;
	}

	static void GenerateKeys(short NumberOfKeys, enCharType CharType)
	{
		for (short i = 0; i < NumberOfKeys; i++)
		{
			cout << "Key [" << i + 1 << "]: " << GenerateKey(CharType) << endl;
		}
	}

	static void Swap(int& Num1, int& Num2)
	{
		int Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}

	static void Swap(double& Num1, double& Num2)
	{
		double Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}

	static void Swap(string& S1, string& S2)
	{
		string Temp = S1;
		S1 = S2;
		S2 = Temp;
	}

	static void Swap(clsDate& Date1, clsDate& Date2)
	{
		clsDate Temp = Date1;
		Date1 = Date2;
		Date2 = Temp;
	}

	static string NumberToText(int Number)
	{

		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
		  "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			return  arr[Number] + " ";

		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return  arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 199)
		{
			return  "One Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 200 && Number <= 999)
		{
			return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 1999)
		{
			return  "One Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 2000 && Number <= 999999)
		{
			return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 1999999)
		{
			return  "One Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 2000000 && Number <= 999999999)
		{
			return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return  "One Billion " + NumberToText(Number % 1000000000);
		}
		else
		{
			return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		}
	}

	static string EncryptText(string Text, short EncryptionKey = 2)
	{
		for (char& Letter : Text)
		{
			Letter = (char)((short)Letter + EncryptionKey);
		}
		return Text;
	}

	static string DecryptText(string Text, short EncryptionKey = 2)
	{
		for (char& Letter : Text)
		{
			Letter = (char)((short)Letter - EncryptionKey);
		}
		return Text;
	}

};

