#pragma once
#include <iostream>
#include <string>

using namespace std;

class clsPerson
{
private:
    string _FirstName;
    string _LastName;
    string _Phone;
    string _Email;

public:
    clsPerson(string FirstName, string LastName, string Email, string Phone)
    {
        _FirstName = FirstName;
        _LastName = LastName;
        _Email = Email;
        _Phone = Phone;
    }

    void SetFirstName(string FirstName) { _FirstName = FirstName; }
    string GetFirstName() { return _FirstName; }

    void SetLastName(string LastName) { _LastName = LastName; }
    string GetLastName() { return _LastName; }

    void SetPhone(string Phone) { _Phone = Phone; }
    string GetPhone() { return _Phone; }

    static bool IsValidEmail(string email) {
        size_t atPos = email.find('@');
        if (atPos == string::npos || atPos == 0 || atPos == email.length() - 1)
            return false;
        
        size_t dotPos = email.find('.', atPos);
        return dotPos != string::npos && dotPos > atPos + 1 && dotPos < email.length() - 1;
    }

    void SetEmail(string Email) { 
        if (!IsValidEmail(Email)) {
            throw invalid_argument("Invalid email format");
        }
        _Email = Email; 
    }
    
    string GetEmail() { return _Email; }

    string GetFullName()
    {
        return _FirstName + " " + _LastName;
    }
};