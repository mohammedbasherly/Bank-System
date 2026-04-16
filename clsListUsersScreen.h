#pragma once

#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h"
#include "clsUser.h"

using namespace std;

class clsListUsersScreen : protected clsScreen
{
private:
	static void _PrintUserRecordLine(clsUser User)
	{
		cout << setw(8) << left << "" << "| " << setw(12) << left << User.UserName();
		cout << "| " << setw(25) << left << User.fullName;
		cout << "| " << setw(12) << left << User.phone;
		cout << "| " << setw(26) << left << User.email;
		cout << "| " << setw(10) << left << User.Password;
		cout << "| " << setw(12) << left << User.Permissions;
	}

public:
	static void ShowUsersList()
	{
		vector<clsUser> vUsers = clsUser::GetUsersList();

		string Title = "\t    List Users Screen";
		string SubTitle = "\t    (" + to_string(vUsers.size()) + ") User(s).";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n\t_______________________________________________________";
		cout << "______________________________________________\n\n";

		cout << setw(8) << left << "" << "| " << left << setw(12) << "UserName";
		cout << "| " << left << setw(25) << "Full Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(26) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(12) << "Permissions";

		cout << "\n\t_______________________________________________________";
		cout << "______________________________________________\n";

		if (!vUsers.empty())
		{
			for (clsUser User : vUsers)
			{
				_PrintUserRecordLine(User);
				cout << endl;
			}
		}
		else
		{
			cout << "\t\t\t\tNo Users Available In the System!";
		}

		cout << "\n\t_______________________________________________________";
		cout << "______________________________________________\n";

	}


};

