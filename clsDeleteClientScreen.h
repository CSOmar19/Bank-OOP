#pragma once
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"


using namespace std;

class clsDeleteClientScreen : protected clsScreen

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


public:

	static void DeleteClient() {

		if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient)) {

			return;

		}

		clsScreen::_ShowPoster("\tDelete Client Screen");
		
	    string AccountNumber = "";
	    cout << "\nEnter Account Number: ";
	    AccountNumber = clsInputValidate::ReadString();
	  
	    while (!clsBankClient::IsClientExist(AccountNumber))
	    {
	        cout << "\nNot Exist, Choose another one: ";
	        AccountNumber = clsInputValidate::ReadString();
	    }
	
	    clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

	    char choice;
	    cout << "\nU Wanna Delete this Client y/n ? "; cin >> choice;
	
	    if (tolower(choice) == 'y') {
	
	        Client.Delete();
	        cout << "\nClient Deleted :)\n";
	        _PrintClient(Client);
	    }
	    else {
	        cout << "\nClient was not deleted\n";
	    }
	
	}

};


