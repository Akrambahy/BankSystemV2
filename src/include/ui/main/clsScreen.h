#pragma once 
#include <iostream>
#include "../../logic/mainClasses/clsUser.h"
#include "../../logic/mainClasses/Global.h"

using namespace std;

class clsScreen{

protected :

static void _DrawScreenHeader(string Title ,string SubTitle="" ){

cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
  

     cout << "\n________________________________"<<Title;
    cout << "__________________________________________\n" << endl;

    if(SubTitle!=""){
             cout << "\n________________________________"<<SubTitle;
    cout << "__________________________________________\n" << endl;

    }
    
cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
  

}

 static bool CheckAccessRights(clsUser::enPermissions Permission)
    {
     
            if (!CurrentUser.CheckAccessPermission(Permission))
            {
                cout << "\t\t\t\t\t______________________________________";
                cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";   
                cout << "\n\t\t\t\t\t______________________________________\n\n";
                return false;
            }
            else
            {
                return true;
            }

    }


};