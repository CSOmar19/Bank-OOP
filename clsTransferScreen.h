#pragma once
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;


class clsTransferScreen : protected clsScreen
{

private:

	static void _PrintClient(clsBankClient Client) {

		cout << "\nClient Card:\n";
		cout << "----------------------------\n";
		cout << "Full Name    : " << Client.FullName();
		cout << "\nAcc. Number  : " << Client.AccountNumber;
		cout << "\nBalance      : " << Client.AccountBalance;
		cout << "\n----------------------------\n";

	}

	static string _ReadAccountNumber(string x) {

		cout << "\nEnter Account Number to Transfer " << x << ": ";

		string acc = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(acc)) {

			cout << "\nClinet Not Exist Enter another one ? ";
			acc = clsInputValidate::ReadString();

		}

		return acc;
	}

	static float _ReadAmount(clsBankClient Client1) {

		cout << "\nEnter Transfer Amount? ";
		int TransferAmount = clsInputValidate::ReadDblNumber();

		while (TransferAmount > Client1.AccountBalance) {

			cout << "\nAmount Exceeds the available Balance, Enter another Amount: ";
			TransferAmount = clsInputValidate::ReadDblNumber();

		}

		return TransferAmount;

	}


public:
	static void ShowTransfer() {

		_ShowPoster("Transfer Screen");


		clsBankClient Client1 = clsBankClient::Find(_ReadAccountNumber("From"));
		_PrintClient(Client1);


		clsBankClient Client2 = clsBankClient::Find(_ReadAccountNumber("to"));
		_PrintClient(Client2);

		float Amount = _ReadAmount(Client1);


		cout << "\nAre U sure U Wanna perform this operations? y/n ? ";
		char Answer;
		cin >> Answer;

		if (tolower(Answer) == 'y')
		{
			if (Client1.Transfer(Amount, Client2, CurrentUser.UserName)) {

				cout << "\nTransfer done Successfully.\n";

				_PrintClient(Client1);
				_PrintClient(Client2);

			}

			else
			{
				cout << "\n\nTransfer Faild :(\n";

			}
		}



	}


	

};



