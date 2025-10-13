#pragma once
#include <iostream>
#include <iomanip>
#include <vector>

#include "../../logic/mainClasses/clsBankClient.h"
#include "../main/clsScreen.h"
#include "../../logic/utilsLib/clsInputValidate.h"

class clsWithdrawClientScreen : protected clsScreen
{

private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.GetFirstName();
        cout << "\nLastName    : " << Client.GetLastName();
        cout << "\nFull Name   : " << Client.GetFullName();
        cout << "\nEmail       : " << Client.GetEmail();
        cout << "\nPhone       : " << Client.GetPhone();
        cout << "\nAcc. Number : " << Client.GetAccountNumber();
        cout << "\nPassword    : " << Client.GetPinCode();
        cout << "\nBalance     : " << Client.GetAccountBalance();
        cout << "\n___________________\n";
    }

public:
    static void ShowWithdrawClientScreen()
    {
        _DrawScreenHeader("Withdraw Client Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter Client Account Number :";

        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "Account Number :" << AccountNumber << "Is Not Found Enter Another One : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);

        double Amount = 0;
        do
        {
            cout << "\nPlease enter withdrawal amount? (must be positive and less than balance) ";
            Amount = clsInputValidate::ReadDblNumber();
            if (Amount <= 0)
                cout << "\nAmount must be greater than zero.\n";
            else if (Amount > Client1.GetAccountBalance())
                cout << "\nAmount exceeds available balance of " << Client1.GetAccountBalance() << endl;
        } while (Amount <= 0 || Amount > Client1.GetAccountBalance());

        cout << "\nAre you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            Client1.Withdraw(Amount);
            cout << "\nAmount Withdraw Successfully.\n";
            cout << "\nNew Balance Is: " << Client1.GetAccountBalance();
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};