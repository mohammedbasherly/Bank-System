#pragma once

#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsUtil.h"

using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:
	static void _PrintClientRecordLine(clsBankClient Client)
	{
		cout << setw(8) << left << "" << "| " << setw(15) << left << Client.AccountNumber();
		cout << "| " << setw(20) << left << Client.fullName;
		cout << "| " << setw(12) << left << Client.Balance << endl;
	}

public:
	static void ShowTotalBalancesScreen()
	{
		vector<clsBankClient> vClients = clsBankClient::GetClientsList();

		string Title = "\tTotal Balances Screen";
		string SubTitle = "\t  (" + to_string(vClients.size()) + ") Clients(s)";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		if (vClients.size() != 0)
		{
			for (clsBankClient Client : vClients)
			{
				_PrintClientRecordLine(Client);
			}
		}
		else
		{
			cout << "\nThere is no Clients in the system.\n";
		}

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n";

		double TotalBalances = clsBankClient::GetTotalBalance();

		cout << "\n\t\tTotal Balances = " << TotalBalances;
		cout << "\n\t\t(" << clsUtil::NumberToText(TotalBalances) << ")\n";



	}

};

