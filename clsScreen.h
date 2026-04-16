#pragma once

#include <iostream>
#include <iomanip>
#include "clsUser.h"
#include "Global.h"
#include "E:/Libraries/C++/clsDate.h"

using namespace std;

class clsScreen
{
protected:
	static void _DrawScreenHeader(string Title = "", string SubTitle = "")
	{
		cout << setw(37) << left << "" << "______________________________________";
		cout << "\n\n" << setw(37) << left << "" << Title;
		if (SubTitle != "")
		{
			cout << "\n" << setw(37) << left << "" << SubTitle;
		}
		cout << "\n" << setw(37) << left << "" << "______________________________________\n";

		cout << "\n" << setw(37) << left << "" << "User: " << CurrentUser.UserName();
		cout << "\n" << setw(37) << left << "" << "Date: " << clsDate::DateToString(clsDate::GetSystemDate());
		cout << "\n" << setw(37) << left << "" << "______________________________________\n\n";

	}

	static bool _CheckAccessRights(clsUser::enPermissions Permission)
	{
		if (CurrentUser.CheckAccessPermission(Permission))
			return true;
		else
		{
			cout << setw(37) << left << "" << "______________________________________";
			cout << "\n\n" << setw(37) << left << "" << "  Access Denied! Contact your Admin.";
			cout << "\n" << setw(37) << left << "" << "______________________________________\n\n";
			return false;
		}
	}

};

