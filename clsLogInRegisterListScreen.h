#pragma once

#include <iostream>
#include "clsScreen.h"
#include <vector>
#include "clsUser.h"

using namespace std;

class clsLogInRegisterListScreen : protected clsScreen
{
private:
	static void _PrintLoginRegisterRecord(clsUser::stLoginRegisterRecord Login)
	{
		cout << setw(8) << left << "" << "| " << setw(24) << left << Login.DateTime;
		cout << "| " << setw(15) << left << Login.UserName;
		cout << "| " << setw(12) << left << Login.Password;
		cout << "| " << setw(12) << left << Login.Permissions;
	}

public:
	static void ShowLogInRegisterListScreen()
	{
		if (!_CheckAccessRights(clsUser::enPermissions::LoginRegister))
		{
			return;
		}

		vector<clsUser::stLoginRegisterRecord> vLogIns = clsUser::GetLoginRegisterList();

		string Title = "\t    LogIn Register List Screen";
		string SubTitle = "\t\t(" + to_string(vLogIns.size()) + ")" + "Record(s)";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(24) << "Date/Time";
		cout << "| " << left << setw(15) << "UserName";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(12) << "Permissions";
		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		if (!vLogIns.empty())
		{
			for (clsUser::stLoginRegisterRecord Login : vLogIns)
			{
				_PrintLoginRegisterRecord(Login);
				cout << endl;
			}
		}
		else
		{
			cout << "\nThere is no Login Registers in the system.\n";
		}

		cout << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;
	}

};

