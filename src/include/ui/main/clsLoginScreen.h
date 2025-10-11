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

static bool _Login(){

bool LoginFaild=false;

string UserName="";
string Password="";
short FaildLoginCount=0;
do{


if(LoginFaild){
    FaildLoginCount++;
    cout<<"\n\nInvalid UserName/Password \n";
    cout<<"You Have Only ["<<(3-FaildLoginCount)<<"] Trials To Login\n\n";
}
if(FaildLoginCount==3){
    cout<<"\n\n You Are Locked After 3 Falid Trials \n\n";
   return false;
}

cout<<"Enter UserName \n";
cin>>UserName;

cout<<"Enter Password \n";
cin>>Password;

CurrentUser = clsUser::Find(UserName,Password);

LoginFaild=CurrentUser.IsEmpty();
}while(LoginFaild);
return true;
clsMainScreen::ShowMainMenu();

}


public :

static bool ShowLoginScreen(){

_DrawScreenHeader("Login Screen")  ;
return _Login();
}
};