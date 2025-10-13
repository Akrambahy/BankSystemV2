#pragma once
#include <iostream>
#include <iomanip>
#include <vector>

#include "../../logic/mainClasses/clsBankClient.h"
#include "../../logic/mainClasses/Global.h"
#include "../main/clsScreen.h"
#include "../../logic/utilsLib/clsInputValidate.h"

class clsTransferScreen :protected clsScreen
{

private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________\n";
        cout << "\nFull Name   : " << Client.GetFullName();
        cout << "\nAccount Number : " << Client.GetAccountNumber();
        cout << "\nBalance     : " << Client.GetAccountBalance();
        cout << "\n___________________\n";

    }

   static string _ReadAccountNumber(string TransferMassage)
    {
        string AccountNumber;
        cout << TransferMassage;
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }

   static float ReadAmount(clsBankClient SourceClient)
   {
       float Amount;

       cout << "\nEnter Transfer Amount? ";

       Amount = clsInputValidate::ReadFloatNumber();

       while (Amount > SourceClient.GetAccountBalance())
       {
           cout << "\nAmount Exceeds the available Balance, Enter another Amount ? ";
           Amount = clsInputValidate::ReadFloatNumber();
       }
       return Amount;
   }

public:

   static void ShowTransferScreen()
    {
      
        _DrawScreenHeader("\tTransfer Screen");

        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("\nPlease Enter Source Account Number: "));

        _PrintClient(SourceClient);

        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber("\nPlease Enter Destination Account Number: "));

        _PrintClient(DestinationClient);

        float Amount = ReadAmount(SourceClient);

        
        cout << "\nAre you sure you want to perform this operation? y/n? ";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            if (SourceClient.Transfer(DestinationClient, Amount, CurrentUser.GetUserName()))
            {
                cout << "\nTransfer completed successfully\n";
            }
            else
            {
                cout << "\nTransfer Failed\n";
            }
        }

        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);


    }

};
