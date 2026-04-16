#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

using namespace std;

class clsFindClientScreen : protected clsScreen
{
private:
	static void _PrintClientCard(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n_________________";
		cout << "\nAcc. Number: " << Client.AccountNumber();
		cout << "\nFirstName: " << Client.firstName;
		cout << "\nLastName: " << Client.lastName;
		cout << "\nEmail: " << Client.email;
		cout << "\nPhone: " << Client.phone;
		cout << "\nPinCode: " << Client.PinCode;
		cout << "\nBalance: " << Client.Balance;
		cout << "\n_________________\n";
	}

public:
	static void ShowFindClientScreen()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::FindClient))
		{
			return;
		}

		_DrawScreenHeader("\t    Find Client Screen");

		string AccountNumber = clsInputValidate::ReadString("\nEnter Account Number: ");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\nAccount Number doesn't exist, choose another one: ");
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		if (!Client.IsEmpty())
		{
			cout << "\nClient is found :)\n";
			_PrintClientCard(Client);
		}
		else
		{
			cout << "\nClient was not found\n";
		}


	}


};

