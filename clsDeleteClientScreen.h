#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsDeleteClientScreen : protected clsScreen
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
	static void ShowDeleteClientScreen()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::DeleteClient))
		{
			return;
		}

		_DrawScreenHeader("\t    Delete Client Screen");

		string AccountNumber = clsInputValidate::ReadString("\nEnter AccountNumber: ");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidate::ReadString("\nAccountNumber does not exist, choose another one: ");
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientCard(Client);

		char Answer = 'y';
		cout << "\nAre you sure you want to delete this client? [y/n]: ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			if (Client.Delete())
			{
				cout << "\nClient Deleted Successfully.\n";
				_PrintClientCard(Client);
			}
			else
				cout << "\nClient Deletion Failed.\n";
		}
		else
		{
			cout << "\nClient Deletion Cancelled.\n";
		}

	}


};

