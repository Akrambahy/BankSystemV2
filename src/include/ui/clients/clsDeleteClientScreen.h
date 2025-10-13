#pragma once
#include <iostream>
#include <iomanip>
#include <vector>

#include "../../logic/mainClasses/clsBankClient.h"
#include "../main/clsScreen.h"
#include "../../logic/utilsLib/clsInputValidate.h"

class clsDeleteClientScreen : protected clsScreen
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
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }
        _DrawScreenHeader("Delete Client Screen");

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

        cout << "\nAre You Sure You Want TO Delete This Client Y/N ?";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {

            if (Client1.Delete())
            {

                cout << "\nClient Deleted Successfully \n";
                _PrintClient(Client1);
            }

            else
            {
                cout << "\nError Client Was Deleted \n";
            }
        }
    }
};