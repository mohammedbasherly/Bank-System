#pragma once

#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include <vector>
#include "clsScreen.h"
using namespace std;


class clsClientsListScreen : protected clsScreen
{
private:
	static void _PrintClientRecordLine(clsBankClient Client)
	{
		cout << setw(8) << left << "" << "| " << setw(15) << left << Client.AccountNumber();
		cout << "| " << setw(20) << left << Client.fullName;
		cout << "| " << setw(12) << left << Client.phone;
		cout << "| " << setw(28) << left << Client.email;
		cout << "| " << setw(10) << left << Client.PinCode;
		cout << "| " << setw(12) << left << Client.Balance;
	}

public:
	static void ShowClientsList()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::ShowClientsList))
		{
			return;
		}

		vector<clsBankClient> vClients = clsBankClient::GetClientsList();

		string Title = "\t    Clients List";
		string SubTitle = "\t    (" + to_string(vClients.size()) + ")" + "Clients(s)";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(28) << "Email";
		cout << "| " << left << setw(10) << "Pin Code";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		for (clsBankClient C : vClients)
		{
			_PrintClientRecordLine(C);
			cout << endl;
		}
		
		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;


	}


};