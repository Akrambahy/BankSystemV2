#pragma once
#include <iostream>
#include <iomanip>
#include <vector>

#include "../../logic/mainClasses/clsBankClient.h"
#include "../main/clsScreen.h"
#include "../../logic/utilsLib/clsUtil.h"
#include "../../logic/utilsLib/clsInputValidate.h"

class clsTotalBalancesClientScreen : protected clsScreen
{

private:
    static void _PrintClientBalanceRecordLine(clsBankClient Client)
    {

        cout << "| " << setw(15) << left << Client.GetAccountNumber();
        cout << "| " << setw(20) << left << Client.GetFullName();
        cout << "| " << setw(12) << left << Client.GetAccountBalance();
    }

public:
    static void ShowTotalBalancesScreen()
    {
        _DrawScreenHeader("Total Balances Screen");

        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();
        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsBankClient Client : vClients)
            {

                _PrintClientBalanceRecordLine(Client);
                cout << endl;
            }

        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        cout << "\n________________________________" << "TotalBalances = " << TotalBalances;
        cout << "__________________________________________\n"
             << endl;

        cout << "\n___________________(" << clsUtil::NumberToText(TotalBalances);
        cout << ")______________________________\n"
             << endl;

        cout << "\n_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
    }
};