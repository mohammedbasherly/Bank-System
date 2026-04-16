#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"

using namespace std;

class clsTransferLogListScreen : protected clsScreen
{
private:
	static void _PrintTransferLogRecord(clsBankClient::stTransferLogRecord TransferLog)
	{
		cout << setw(8) << left << "" << "| " << left << setw(24) << TransferLog.DateTime;
		cout << "| " << left << setw(12) << TransferLog.SAccountNumber;
		cout << "| " << left << setw(12) << TransferLog.DAccountNumber;
		cout << "| " << left << setw(8) << TransferLog.Amount;
		cout << "| " << left << setw(12) << TransferLog.SBalanceAfter;
		cout << "| " << left << setw(12) << TransferLog.DBalanceAfter;
		cout << "| " << left << setw(10) << TransferLog.UserName;
	}

public:
	static void ShowTransferLogListScreen()
	{
		vector<clsBankClient::stTransferLogRecord> vTransferLog = clsBankClient::GetTransferLogList();

		string Title = "\t    Transfer Log List Screen";
		string SubTitle = "\t\t(" + to_string(vTransferLog.size()) + ") Record(s).";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(24) << "Date/Time";
		cout << "| " << left << setw(12) << "S.AccNumber";
		cout << "| " << left << setw(12) << "D.AccNumber";
		cout << "| " << left << setw(8) << "Amount";
		cout << "| " << left << setw(12) << "S.Balance";
		cout << "| " << left << setw(12) << "D.Balance";
		cout << "| " << left << setw(10) << "UserName";
		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		if (!vTransferLog.empty())
		{
			for (clsBankClient::stTransferLogRecord TransferLog : vTransferLog)
			{
				_PrintTransferLogRecord(TransferLog);
				cout << endl;
			}
		}
		else
		{
			cout << "\nThere is no Transfer Logs in the system.\n";
		}

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;
	}

};

