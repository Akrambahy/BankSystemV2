#pragma once
#include <iostream>
#include <string>
#include <filesystem>
#include "../../logic/mainClasses/clsPerson.h"
#include "../utilsLib/clsString.h"
#include "../utilsLib/clsDate.h"
#include "../utilsLib/clsUtil.h"
#include <vector>
#include <fstream>

using namespace std;


static string GetUserDataFilePath()
{
    filesystem::path basePath = filesystem::current_path();
    return (basePath / "include" / "data" / "Users.txt").string();
}
static string GetLoginRegisterFilePath()
{
    vector<filesystem::path> possiblePaths = {
        filesystem::current_path() / "include" / "data" / "LoginRegister.txt",
        filesystem::current_path() / "src" / "include" / "data" / "LoginRegister.txt",
        "LoginRegister.txt",
        "src/LoginRegister.txt",
        "../src/include/data/LoginRegister.txt",
        "../../src/include/data/LoginRegister.txt"};

    for (const auto &path : possiblePaths)
    {
        if (filesystem::exists(path))
        {
            return path.string();
        }
    }

    return (filesystem::current_path() / "include" / "data" / "LoginRegister.txt").string();
}

    struct stLoginRegisterRecord
    {
        string DateTime;
        string UserName;
        string Password;
        int Permissions;

    };
class clsUser : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;

    bool _MarkedForDelete = false;
    
    static stLoginRegisterRecord  _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#")
    {
        stLoginRegisterRecord LoginRegisterRecord;


        vector <string> LoginRegisterDataLine = clsString::Split(Line, Seperator);
        LoginRegisterRecord.DateTime = LoginRegisterDataLine[0];
        LoginRegisterRecord.UserName = LoginRegisterDataLine[1];
        LoginRegisterRecord.Password = LoginRegisterDataLine[2];
        LoginRegisterRecord.Permissions = stoi(LoginRegisterDataLine[3]);

        return LoginRegisterRecord;

    };

string _PrepareLogInRecord( string Seperator = "#//#")
    {
        string LoginRecord = "";
        LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
        LoginRecord += _UserName + Seperator;
        LoginRecord +=clsUtil::EncryptText( _Password ) + Seperator;
        LoginRecord += to_string(_Permissions);
        return LoginRecord;
    }

    static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
    {
        vector<string> vUserData;
        vUserData = clsString::Split(Line, Seperator);

        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
                       vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5]), stoi(vUserData[6]));
    }


    static string _ConvertUserObjectToLine(clsUser User, string Seperator = "#//#")
    {

        string UserRecord = "";
        UserRecord += User.GetFirstName() + Seperator;
        UserRecord += User.GetLastName() + Seperator;
        UserRecord += User.GetEmail() + Seperator;
        UserRecord += User.GetPhone() + Seperator;
        UserRecord += User.GetUserName() + Seperator;
        UserRecord +=clsUtil::EncryptText( User.GetPassword())+ Seperator;
        UserRecord += to_string(User.GetPermissions());

        return UserRecord;
    }

    static vector<clsUser> _LoadUsersDataFromFile()
    {
        vector<clsUser> vUsers;
        string filePath = GetUserDataFilePath();

        cout << "Attempting to open users file at: " << filePath << endl;

        fstream MyFile;
        MyFile.open(filePath, ios::in);

        if (!MyFile.is_open())
        {
            cerr << "\nError: Cannot open users file: " << filePath << endl;
            cerr << "Current working directory: " << filesystem::current_path() << endl;
            return vUsers;
        }

        string Line;
        while (getline(MyFile, Line))
        {
            if (!Line.empty() && Line[0] != '/')
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                vUsers.push_back(User);
            }
        }

        MyFile.close();
        return vUsers;
    }

    static void _SaveUsersDataToFile(vector<clsUser> vUsers)
    {
        string filePath=GetUserDataFilePath();
        fstream MyFile;
        MyFile.open(filePath, ios::out);

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsUser U : vUsers)
            {
                if (U.MarkedForDeleted() == false)
                {
                    DataLine = _ConvertUserObjectToLine(U);
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser &U : _vUsers)
        {
            if (U.GetUserName() == _UserName)
            {
                U = *this;
                break;
            }
        }

        _SaveUsersDataToFile(_vUsers);
    }

    void _AddNew()
    {

        _AddDataLineToFile(_ConvertUserObjectToLine(*this));
    }

    void _AddDataLineToFile(string stDataLine)
    {
        string filePath=GetUserDataFilePath();
        fstream MyFile;
        MyFile.open(filePath, ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }
    }

    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

public:


    clsUser(enMode Mode, string FirstName, string LastName,
            string Email, string Phone, string UserName, string Password,
            int Permissions) : clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    }
    enum enPermissions
    {
        eAll = -1,
        pListClients = 1,
        pAddNewClient = 2,
        pDeleteClient = 4,
        pUpdateClients = 8,
        pFindClient = 16,
        pTranactions = 32,
        pManageUsers = 64,
        pShowLogInRegister= 128
    };
    


    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }

    string GetUserName()
    {
        return _UserName;
    }

    void SetUserName(string UserName)
    {
        _UserName = UserName;
    }


    void SetPassword(string Password)
    {
        _Password = Password;
    }

    string GetPassword()
    {
        return _Password;
    }

    void SetPermissions(int Permissions)
    {
        _Permissions = Permissions;
    }

    int GetPermissions()
    {
        return _Permissions;
    }

    static clsUser Find(string UserName)
    {
        string filePath = GetUserDataFilePath();
        fstream MyFile;
        MyFile.open(filePath, ios::in);

        if (!MyFile.is_open())
        {
            cerr << "\nError: Cannot open users file: " << filePath << endl;
            return _GetEmptyUserObject();
        }
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.GetUserName() == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }

            MyFile.close();
        }

        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password)
    {
        string filePath = GetUserDataFilePath();
        fstream MyFile;
        MyFile.open(filePath, ios::in);

        if (!MyFile.is_open())
        {
            cerr << "\nError: Cannot open users file: " << filePath << endl;
            return _GetEmptyUserObject();
        }
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.GetUserName() == UserName && User.GetPassword() == Password)
                {
                    MyFile.close();
                    return User;
                }
            }

            MyFile.close();
        }
        return _GetEmptyUserObject();
    }
    

    enum enSaveResults
    {
        svFaildEmptyObject = 0,
        svSucceeded = 1,
        svFaildUserExists = 2
    };

    enSaveResults Save()
    {

        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            if (IsEmpty())
            {
                return enSaveResults::svFaildEmptyObject;
            }
        }

        case enMode::UpdateMode:
        {
            _Update();
            return enSaveResults::svSucceeded;

            break;
        }

        case enMode::AddNewMode:
        {
            if (clsUser::IsUserExist(_UserName))
            {
                return enSaveResults::svFaildUserExists;
            }
            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

            break;
        }
        }
        return enSaveResults::svFaildEmptyObject;
    }

    static bool IsUserExist(string UserName)
    {

        clsUser User = clsUser::Find(UserName);
        return (!User.IsEmpty());
    }

    bool Delete()
    {
        vector<clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser &U : _vUsers)
        {
            if (U.GetUserName() == _UserName)
            {
                U._MarkedForDelete = true;
                break;
            }
        }

        _SaveUsersDataToFile(_vUsers);

        *this = _GetEmptyUserObject();

        return true;
    }

    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector<clsUser> GetUsersList()
    {
        return _LoadUsersDataFromFile();
    }

    bool CheckAccessPermission(enPermissions Permission)
    {
        if (this->_Permissions == enPermissions::eAll)
        {
            return true;
        }
        if ((this->_Permissions & Permission) == Permission)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    void RegisterLogIn()
    {
        string stDataLine = _PrepareLogInRecord();
        string filePath = GetLoginRegisterFilePath();

        filesystem::path p = filesystem::path(filePath); // to Fix Registreing Path
        filesystem::create_directories(p.parent_path());

        fstream MyFile;
        MyFile.open(filePath, ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    static  vector <stLoginRegisterRecord> GetLoginRegisterList()
     {
         vector <stLoginRegisterRecord> vLoginRegisterRecord;
    string filePath = GetLoginRegisterFilePath();

        filesystem::path p = filesystem::path(filePath); // to Fix Registreing Path
        filesystem::create_directories(p.parent_path());


         fstream MyFile(filePath, ios::in);

         if (MyFile.is_open())
         {

             string Line;

             stLoginRegisterRecord LoginRegisterRecord;

             while (getline(MyFile, Line))
             {

                 LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(Line);

                 vLoginRegisterRecord.push_back(LoginRegisterRecord);

             }

             MyFile.close();

         }

         return vLoginRegisterRecord;

     }
};
