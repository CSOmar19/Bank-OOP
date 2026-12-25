#pragma once
#include "Global.h"
#include "clsMainScreen.h"
#include "clsScreen.h"
#include <iostream>
#include <iomanip>
#include "clsUser.h"




class clsLoginScreen : protected clsScreen

{

private:
    static bool _Login()
    {
        string Username, Password;
        int tryy = 3;

        do
        {
            cout << "\nEnter User Name ? ";
            cin >> Username;

            cout << "\nEnter Password ? ";
            cin >> Password;

            tryy--;

            CurrentUser = clsUser::Find(Username, Password);

            if (CurrentUser.IsEmpty())
            {
                cout << "\nInvalid Username/Password!\nU have " << tryy << " Trials to login.\n";
                
            }

        } while (CurrentUser.IsEmpty() && tryy != 0);

        if (CurrentUser.IsEmpty())
        {
            cout << "\nYour are Locked after 3 faild trails\n";
            return false;
        }

        CurrentUser.SaveRegFile();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:
    static bool LoginScreen() {
        system("cls");
        _ShowPoster("Login Screen");
        return _Login();
    }
};


