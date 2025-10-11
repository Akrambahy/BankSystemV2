#pragma once 
#include <iostream>
#include "../../logic/mainClasses/Global.h"
#include "clsMainScreen.h"
#include "../../logic/mainClasses/clsUser.h"
#include "../main/clsScreen.h"

using namespace std ;

class clsLoginScreen :protected clsScreen 
{
private :

static void _Login(){

bool LoginFaild=false;

string UserName="";
string Password="";

do{

if(LoginFaild){
    cout<<"\n\nInvalid UserName/Password \n\n";
}
cout<<"Enter UserName \n";
cin>>UserName;

cout<<"Enter Password \n";
cin>>Password;

CurrentUser = clsUser::Find(UserName,Password);

LoginFaild=CurrentUser.IsEmpty();
}while(LoginFaild);

clsMainScreen::ShowMainMenu();

}


public :

static void ShowLoginScreen(){

_DrawScreenHeader("Login Screen")  ;
_Login();
}
};