#pragma once
#include <iostream>
#include <iomanip>

#include "../main/clsScreen.h"
#include "../../logic/utilsLib/clsInputValidate.h"

#include "clsListUsersScreen.h"
#include "clsAddUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

using namespace std;

class clsManageUsersScreen : protected clsScreen
{

private:
    enum enManageUsersOptions
    {
        eListUsers = 1,
        eAddNewUser = 2,
        eDeleteUser = 3,
        eUpdateUser = 4,
        eFindUser = 5,
        eMainMenu = 6,
    };

    static short _ReadMainMenuOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number Between [1] To [8]");
        return Choice;
    };

    static void _GoBackToManageUsersMenu()
    {
        ShowManageUsersMenu();
    }

    static void _ShowListUsersScreen()
    {
        clsListUsersScreen::ShowUsersList();
    }
    static void _ShowAddNewUserScreen()
    {
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }
    static void _ShowDeleteUserScreen()
    {
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }
    static void _ShowUpdateUserScreen()
    {
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }
    static void _ShowFindUserScreen()
    {
        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _PerformManageUsersOption(enManageUsersOptions MangeUsersOption)
    {
        switch (MangeUsersOption)
        {
        case enManageUsersOptions::eListUsers:
            _ShowListUsersScreen();
            _GoBackToManageUsersMenu();
            break;
        case enManageUsersOptions::eAddNewUser:
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenu();
            break;
        case enManageUsersOptions::eDeleteUser:
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenu();
            break;
        case enManageUsersOptions::eUpdateUser:
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenu();
            break;
        case enManageUsersOptions::eFindUser:
            _ShowFindUserScreen();
            _GoBackToManageUsersMenu();
            break;
        case enManageUsersOptions::eMainMenu:
            break;

        default:
            break;
        }
    }

public:
    static void ShowManageUsersMenu()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
        {
            return;
        }
        _DrawScreenHeader("\t Manage Users Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Manage Users Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformManageUsersOption((enManageUsersOptions)_ReadMainMenuOption());
    }
};
