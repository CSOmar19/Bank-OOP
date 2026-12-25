#pragma once
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>

class clsTotalBalancesScreen : protected clsScreen
{
   private:

       static void _PrintClientRecordLine(clsBankClient Client)
       {

           cout << "| " << setw(15) << left << Client.AccountNumber;
           cout << "| " << setw(20) << left << Client.FullName();
           cout << "| " << setw(12) << left << Client.AccountBalance;

       }

public:

    static void TotalBalancesScreen() {

        vector <clsBankClient> vClients = clsBankClient::Load();

        string sub = "\t   (" + to_string(vClients.size()) + ") Client(s).";

        clsScreen::_ShowPoster("\t Balances List Screen", sub);

        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsBankClient C : vClients)
            {

                _PrintClientRecordLine(C);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;


        cout << "\t\t\t\t\tTotal Balances : " << clsBankClient::GetTotalBalances() << endl;
    }
};

