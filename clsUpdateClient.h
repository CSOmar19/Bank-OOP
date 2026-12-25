#pragma once
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"


class clsUpdateClient : protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber;
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }
    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\nEnter FirstName: ";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter LastName: ";
        Client.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        Client.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        Client.Phone = clsInputValidate::ReadString();

        cout << "\nEnter PinCode: ";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "\nEnter Account Balance: ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
    }


public:

	static void UpdateClient()
{
        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients)) {

            return;

        }


    clsScreen::_ShowPoster("\tUpdate Client Screen");

    string AccountNumber = "";

    cout << "\nEnter Account Number: ";
    AccountNumber = clsInputValidate::ReadString();

    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nNot Found Client, Choose another one: ";
        AccountNumber = clsInputValidate::ReadString();
    }

    clsBankClient Client = clsBankClient::Find(AccountNumber);

    _PrintClient(Client);

    char choice;
    cout << "\nU Wanna Update this Client y/n ? "; cin >> choice;

    if (tolower(choice) == 'y') {

        cout << "\n\nUpdate Client Info:\n";

        _ReadClientInfo(Client);

        clsBankClient::enSaveResults SaveResult;

        SaveResult = Client.Save();

        if (SaveResult == clsBankClient::enSaveResults::svSucceeded)
        {
            cout << "\nClient Updated Successfully.";
            _PrintClient(Client);
        }

    }

    else {
        cout << "\nClient was not Updated\n";
    }

    } 

};

