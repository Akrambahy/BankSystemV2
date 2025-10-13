#pragma once
#include <iostream>
#include <iomanip>

#include "../../logic/utilsLib/clsInputValidate.h"
#include "../main/clsScreen.h"
#include "../clients/clsClientListScreen.h"
#include "../clients/clsAddClientScreen.h"
#include "../clients/clsDeleteClientScreen.h"
#include "../clients/clsUpdateClientScreen.h"
#include "../clients/clsFindClientScreen.h"
#include "../transactios/clsTransactionsMenuScreen.h"
#include "../manageIUsers/clsManageUsersScreen.h"
#include "../systemInfo/clsLogInRegisterScreen.h"
#include "../../logic/mainClasses/clsUser.h"
#include "../../logic/mainClasses/Global.h"

class clsMainScreen : protected clsScreen
{
private:
    enum enMainMenuOptions
    {
        eListClients = 1,
        eAddNewClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eShowTransactionsMenu = 6,
        eManageUsers = 7,
        eShowLoginRegister = 8,
        eExit = 9
    };

    static short _ReadMainMenuOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 9]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 9, "Enter Number Between [1] To [9]");
        return Choice;
    }

    static void _GoBackToMainMenu()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowMainMenu();
    }

    static void _ShowAllClientsScreen()
    {
        clsShowClientListScreen::ShowClientsList();
    }
    static void _ShowAddNewClientScreen()
    {
        clsAddNewClientScreen::AddNewClient();
    }
    static void _ShowDeleteClientsScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }
    static void _ShowUpdateClientScreen()
    {
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }
    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
    }
    static void _ShowTransactionsMenuScreen()
    {
        clsTransactionsMenuScreen::ShowTransactionsMenuScreen();
    }
    static void _ShowManageUsersScreen()
    {
        clsManageUsersScreen::ShowManageUsersMenu();
    }
    static void _ShowLoginRegisterScreen()
    {
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }
    static void _Logout()
    {
        CurrentUser = clsUser::Find("", "");
    }

    static void _PerformMainMenuOption(enMainMenuOptions MainMenuOption)
    {

        switch (MainMenuOption)
        {
        case enMainMenuOptions::eListClients:
            _ShowAllClientsScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eAddNewClient:
            _ShowAddNewClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eDeleteClient:
            _ShowDeleteClientsScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eUpdateClient:
            _ShowUpdateClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eFindClient:
            _ShowFindClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eShowTransactionsMenu:
            _ShowTransactionsMenuScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eManageUsers:
            _ShowManageUsersScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eShowLoginRegister:
            _ShowLoginRegisterScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eExit:
            _Logout();
            break;

        default:
            break;
        }
    }

public:
    static void ShowMainMenu()
    {

        system("cls");
        _DrawScreenHeader("\tMain Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Show Login Register .\n";
        cout << setw(37) << left << "" << "\t[9] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformMainMenuOption((enMainMenuOptions)_ReadMainMenuOption());
    }
};