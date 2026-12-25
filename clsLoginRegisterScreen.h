#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"


using namespace std;

class clsLoginRegisterScreen : protected clsScreen

{

private:

    static void _PrintRegRecordLine(stLoginRegister User)
    {
        cout << "| " << setw(28) << left << User.Date;
        cout << "| " << setw(20) << left << User.UserName;
        cout << "| " << setw(12) << left << User.Password;
        cout << "| " << setw(12) << left << User.Permissions;
    }


public:


    static void LogReg()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pLoginRegister)) {

            return;

        }

        vector<stLoginRegister> vUsers = clsUser::LoadReg();

        string sub = "\t   (" + to_string(vUsers.size()) + ") Record(s).";

        clsScreen::_ShowPoster("\t Login Register List Screen", sub);

        cout << "\n";
        cout << "__________________________________________________________________________________________\n";

        cout << "| " << left << setw(28) << "Date";
        cout << "| " << left << setw(20) << "User Name";
        cout << "| " << left << setw(12) << "Password";
        cout << "| " << left << setw(12) << "Permissions";

        cout << "\n";
        cout << "__________________________________________________________________________________________\n";

        if (vUsers.size() == 0)
        {
            cout << "\t\t\t\tNo Login Register Available In the System!";
        }
        else
        {
            for (stLoginRegister R : vUsers)
            {
                _PrintRegRecordLine(R);
                cout << endl;
            }
        }

        cout << "__________________________________________________________________________________________\n";
    }

};