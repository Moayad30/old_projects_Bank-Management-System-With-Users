#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <limits>
using  namespace std ;

void ClearScreen()
{
#ifdef _WIN32
    ClearScreen();
#else
    system("clear");
#endif
}

void PauseScreen()
{
    cout << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


enum enWhatChoose {Show = 1 , Add = 2 , Delete = 3 , Update = 4 , Find = 5 ,Transactions = 6 , ManageUsers = 7 ,logout = 8};
enum enWhatChooseTransaction {Deposit1 = 1 , Withdraw1 = 2 , TotalBalances = 3 , ShowMainMenu1 = 4 };
enum enWhatChooseManageUsers {ShowListUsers = 1 , AddUser = 2 , DeleteUser = 3 , UpdateUser = 4 , FindUser = 5 , MainMenu = 6};
enum enMainMenuPermissions {eAll = -1 , pListClients = 1 , pAddClients = 2 , pDeleteClients = 4 ,
                            pUpdateClients = 8 , pFindClients = 16 , pTransactions = 32 ,
                            pManageUsers = 64};

const string FileClients = "Clients.txt" ;
const string FileUsers = "Users.txt" ;

struct stClient
{
    string AccountNumber ;
    string PINcode ;
    string Name ;
    string Phone ;
    double AccountBalance ;
    bool MarkIt = false ;
};

struct stUser{
    string Username ;
    string Password ;
    int Permissions ;
    bool MarkIt = false;
};



stUser CurrentUser ;

void ShowMainMenu() ;
void GoToMainScreen() ;

bool CheckAccessPermission(enMainMenuPermissions Permission)
{
    if(CurrentUser.Permissions == enMainMenuPermissions::eAll)
        return true ;
    if((CurrentUser.Permissions & Permission) == Permission)
        return true ;
    else
        return false ;
}

void MessageDenied()
{
    cout << "====================================================" << endl ;
    cout << "Access Denied," << endl ;
    cout << "You don't have Permission To Do this," << endl ;
    cout << "Please Connect your Admin." << endl ;
    cout << "====================================================" << endl ;
}

vector <string> SplitLine(string Line, string separator = "/##/")
{
    vector <string> vString ;

    string s ;
    int pos = 0 ;
    while((pos = Line.find(separator)) != std::string::npos)
    {
        s = Line.substr(0 , pos) ;
        vString.push_back(s) ;
        Line.erase(0,pos + separator.length()) ;
    }
    vString.push_back(Line) ;
    return vString ;
}

stClient ConvertSplitToRecord(string line)
{
    stClient Client ;
    vector <string > vString = SplitLine(line) ;

    Client.AccountNumber = vString[0] ;
    Client.PINcode = vString[1] ;
    Client.Name = vString[2] ;
    Client.Phone = vString[3] ;
    Client.AccountBalance = stod(vString[4]);

    return Client ;
}

stUser ConvertSplitToRecord_User(string line)
{
    stUser User ;
    vector <string > vString = SplitLine(line) ;

    User.Username = vString[0] ;
    User.Password = vString[1] ;
    User.Permissions = stoi(vString[2]) ;

    return User ;
}

vector <stClient> LoadDataFormFile()
{
    vector <stClient>  DataClients ;
    stClient Client ;

    fstream MyFile ;
    MyFile.open(FileClients , ios::in);

    string line ;
    if(MyFile.is_open())
    {
        while (getline(MyFile , line))
        {
            Client = ConvertSplitToRecord(line) ;
            DataClients.push_back(Client) ;
        }
        MyFile.close() ;
    }
    return DataClients ;
}

vector <stUser> LoadDataUsersFormFile()
{
    vector <stUser>  DataUsers ;
    stUser User ;

    fstream MyFile ;
    MyFile.open(FileUsers , ios::in);

    string line ;
    if(MyFile.is_open())
    {
        while (getline(MyFile , line))
        {
            User = ConvertSplitToRecord_User(line) ;
            DataUsers.push_back(User) ;
        }
        MyFile.close() ;
    }
    return DataUsers ;
}

void PrintDataForOneClient(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PINcode ;
    cout << "| " << setw(25) << left << Client.Name ;
    cout << "| " << setw(13) << left << Client.Phone ;
    cout << "| " << setw(15) << left << Client.AccountBalance ;
}

void PrintListDataClients()
{
    if(!CheckAccessPermission(enMainMenuPermissions::pListClients))
    {
        MessageDenied() ;
        return;
    }

    vector <stClient> DataClients = LoadDataFormFile();
    cout << "\t\t\tClient List (" << DataClients.size() << ") Client(s)." << endl ;
    cout << "__________________________________________________________________________________" << endl ;
    cout << "| " << setw(15) << left << "Account Number" ;
    cout << "| " << setw(10) << left << "Pin Code" ;
    cout << "| " << setw(25) << left << "Client Name" ;
    cout << "| " << setw(13) << left << "Phone" ;
    cout << "| " << setw(15) << left << "Balance" ;
    cout << "\n__________________________________________________________________________________" << endl ;

    if(DataClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else
        for(stClient c : DataClients)
        {
            PrintDataForOneClient(c) ;
            cout << endl ;
        }
    cout << "\n__________________________________________________________________________________\n" << endl ;
}

void PrintDataForOneUser(stUser User)
{
    cout << "| " << setw(20) << left << User.Username;
    cout << "| " << setw(10) << left << User.Password ;
    cout << "| " << setw(15) << left << User.Permissions ;
}

void PrintListDataUsers()
{
    vector <stUser> DataUsers = LoadDataUsersFormFile() ;
    cout << "\t\t\tUsers List (" << DataUsers.size() << ") Users(s)." << endl ;
    cout << "__________________________________________________________________________________" << endl ;
    cout << "| " << setw(20) << left << "User Name" ;
    cout << "| " << setw(10) << left << "Password" ;
    cout << "| " << setw(15) << left << "Permissions" ;
    cout << "\n__________________________________________________________________________________" << endl ;

    if(DataUsers.size() == 0)
        cout << "\t\t\t\tNo Users Available In the System!";
    else
        for(stUser c : DataUsers)
        {
            PrintDataForOneUser(c) ;
            cout << endl ;
        }
    cout << "\n__________________________________________________________________________________\n" << endl ;
}


string ConvertRecordToLine(stClient Client, string Separator = "/##/")
{
    string line ;

    line += Client.AccountNumber + Separator ;
    line += Client.PINcode + Separator ;
    line += Client.Name + Separator ;
    line += Client.Phone + Separator ;
    line += to_string(Client.AccountBalance)  ;

    return line ;
}

string ConvertRecordToLine_User(stUser User, string Separator = "/##/")
{
    string line ;

    line += User.Username + Separator ;
    line += User.Password+ Separator ;
    line += to_string(User.Permissions) ;

    return line ;
}

bool IsFindClient(string AccountNumber)
{


    fstream MyFile;
    MyFile.open(FileClients, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertSplitToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }

        }
        MyFile.close();
    }
    return false;
}

bool IsFindUser(string Username)
{
    fstream MyFile;
    MyFile.open(FileUsers, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stUser User;

        while (getline(MyFile, Line))
        {
            User = ConvertSplitToRecord_User(Line);
            if (User.Username == Username)
            {
                MyFile.close();
                return true;
            }
        }
        MyFile.close();
    }
    return false ;
}

bool FindClientAndGetHisInfo(vector <stClient> & DataClients , string AccountNumber , stClient & Client)
{
    for(stClient c : DataClients)
    {
        if (c.AccountNumber == AccountNumber)
        {
            Client = c ;
            return true;
        }
    }
    return false ;
}

bool FindUserForLoginOperation(string Username , string  Password , stUser & CurrentUser)
{
    vector <stUser> DataUsers = LoadDataUsersFormFile() ;

    for(stUser & c : DataUsers)
    {
        if (c.Username == Username && c.Password == Password)
        {
            CurrentUser = c ;
            return true;
        }
    }
    return false ;
}

bool FindUserAndGetHisInfo(vector <stUser> & DataUsers , stUser & User , string Username)
{
    for(stUser & c : DataUsers)
    {
        if (c.Username == Username)
        {
            User = c ;
            return true;
        }
    }
    return false ;
}

stClient ReadDataClient()
{
    stClient NewClient ;

    cout << "\nEnter Account Number? " ;
    getline(cin >> ws , NewClient.AccountNumber) ;

    while(IsFindClient(NewClient.AccountNumber))
    {
        cout << "This Account Number [" << NewClient.AccountNumber << "]is already exist , enter another account? " ;
        getline(cin >> ws , NewClient.AccountNumber) ;
    }

    cout << "Enter PIN code? " ;
    getline(cin >> ws , NewClient.PINcode) ;

    cout << "Enter Name? " ;
    getline(cin >> ws , NewClient.Name) ;

    cout << "Enter Phone? " ;
    getline(cin >> ws ,NewClient.Phone);

    cout << "Enter Balance? " ;
    cin >> NewClient.AccountBalance ;

    return NewClient ;
}

int ReadPermissions()
{
    int Permissions = 0 ;

    char Answer = 'n' ;
    cout << "Do you want to give full access? [y/n]? " ;
    cin >> Answer ;

    cout << endl ;
    if(Answer == 'y' || Answer == 'Y')
    {
        return  -1 ;
    }

    cout << "Do you want to give access to:" << endl ;

    cout << "Show Client List? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pListClients ;
    }

    cout << "Add New Client? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pAddClients ;
    }

    cout << "Delete Client? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pDeleteClients ;
    }

    cout << "Update Client? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pUpdateClients ;
    }

    cout << "Find Client? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pFindClients ;
    }

    cout << "transactions? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pTransactions ;
    }

    cout << "Manage Users? [y/n]? " ;
    cin >> Answer ;
    if (Answer == 'y' || Answer == 'Y')
    {
        Permissions += enMainMenuPermissions::pManageUsers ;
    }

    return Permissions ;
}

stUser ReadDataUser()
{
    stUser NewUser ;

    cout << "\nEnter username? " ;
    getline(cin >> ws , NewUser.Username) ;

    while(IsFindUser(NewUser.Username))
    {
        cout << "This user with username [" << NewUser.Username << "]is already exist , enter another username? " ;
        getline(cin >> ws , NewUser.Username) ;
    }

    cout << "Enter Password? " ;
    getline(cin >> ws , NewUser.Password) ;

    NewUser.Permissions = ReadPermissions() ;

    return NewUser ;
}

void AddClientToFile(string line)
{
    fstream MyFile ;
    MyFile.open(FileClients , ios::out | ios::app) ;

    if(MyFile.is_open())
    {
        MyFile << line << endl ;
        MyFile.close() ;
    }
}

void AddUserToFile(string line)
{
    fstream MyFile ;
    MyFile.open(FileUsers , ios::out | ios::app) ;

    if(MyFile.is_open())
    {

        MyFile << line << endl ;

        MyFile.close() ;
    }
}

void AddOneClient()
{
    stClient Client ;
    Client = ReadDataClient() ;
    AddClientToFile(ConvertRecordToLine(Client)) ;
}

void AddOneUser ()
{
    stUser user ;
    user = ReadDataUser() ;
    AddUserToFile(ConvertRecordToLine_User(user)) ;
}

void AddNewClient()
{

    if(!CheckAccessPermission(enMainMenuPermissions::pAddClients))
    {
        MessageDenied() ;
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n-----------------------------------\n\n";

    char c = 'n' ;
    do
    {
        cout << "Adding New Client:\n" ;

        AddOneClient() ;

        cout  << "\nClient Added successfully, Do you want add more clients? [y/n]? " << endl ;
        cin >> c ;
    }
    while(c == 'y' || c == 'Y') ;
}

void AddNewUser()
{
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Users Screen";
    cout << "\n-----------------------------------\n\n";

    char c = 'n' ;
    do
    {
        cout << "Adding New User:\n" ;

        AddOneUser() ;

        cout  << "\nUser Added successfully, Do you want add more Users? [y/n]? " << endl ;
        cin >> c ;
    }
    while(c == 'y' || c == 'Y') ;
}

void MarkClientToDelete(vector <stClient> & DataClients , string AccountNumber)
{
    for(stClient & c : DataClients)
    {
        if(c.AccountNumber == AccountNumber)
        {
            c.MarkIt = true ;
            return ;
        }
    }
}

void MarkUserToDelete(vector <stUser> & DataUsers , string username)
{
    for(stUser & c : DataUsers)
    {
        if(c.Username == username)
        {
            c.MarkIt = true ;
            return ;
        }
    }
}

void PrintClientCard(stClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccount Number: " << Client.AccountNumber;
    cout << "\nPin Code     : " << Client.PINcode ;
    cout << "\nName         : " << Client.Name;
    cout << "\nPhone        : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
    cout << "\n-----------------------------------\n";
}

void PrintUserCard(stUser User)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nUsername     : " << User.Username;
    cout << "\nPassword     : " << User.Password ;
    cout << "\nPermissions  : " << to_string(User.Permissions) ;
    cout << "\n-----------------------------------\n";
}

void SaveChangesOnFile(vector <stClient> & DataClients)
{
    fstream MyFile ;
    string line ;
    MyFile.open(FileClients , ios::out) ;

    if(MyFile.is_open())
    {
        for(stClient c : DataClients)
        {
            if(c.MarkIt == false)
            {
                line = ConvertRecordToLine(c) ;
                MyFile << line << endl ;
            }
        }
        MyFile.close() ;
    }
}

void SaveChangesOnFile_Users(vector <stUser> & DataUsers)
{
    fstream MyFile ;
    string line ;
    MyFile.open(FileUsers , ios::out) ;

    if(MyFile.is_open())
    {
        for(stUser c : DataUsers)
        {
            if(c.MarkIt == false)
            {
                line = ConvertRecordToLine_User(c) ;
                MyFile << line << endl ;
            }
        }
        MyFile.close() ;
    }
}

string ReadClientAccountNumber()
{
    string AccountNumber ;
    cout << "Enter Account Number,please? " ;
    cin >> AccountNumber ;
    return AccountNumber ;
}

void DeleteClientByAccountNumber(string AccountNumber , vector <stClient> & DataClients)
{
    char Answer = 'n' ;
    stClient Client ;

    if(FindClientAndGetHisInfo(DataClients, AccountNumber, Client))
    {
        PrintClientCard(Client) ;
        cout << "Are you sure you want to delete this client? [y/n]? " ;
        cin >> Answer;

        if(Answer == 'y' || Answer == 'Y')
        {
            MarkClientToDelete(DataClients,AccountNumber) ;
            SaveChangesOnFile(DataClients) ;


            DataClients = LoadDataFormFile() ;
            cout << "Client Deleted Successfully" << endl ;
        }

    }
    else
    {
        cout << "Client with Account Number [" << AccountNumber << "] is not found!" << endl ;
    }

}

void DeleteUserByUsername(string Username , vector <stUser> & DataUsers)
{
    char Answer = 'n' ;
    stUser User ;

    if(FindUserAndGetHisInfo(DataUsers, User , Username))
    {
        PrintUserCard(User) ;
        cout << "Are you sure you want to delete this user? [y/n]? " ;
        cin >> Answer;

        if(Answer == 'y' || Answer == 'Y')
        {
            MarkUserToDelete(DataUsers, Username) ;
            SaveChangesOnFile_Users(DataUsers) ;


            DataUsers = LoadDataUsersFormFile() ;
            cout << "User Deleted Successfully" << endl ;
        }

    }
    else
    {
        cout << "User with username [" << Username << "] is not found!" << endl ;
    }

}

void DeleteClient()
{
    if(!CheckAccessPermission(enMainMenuPermissions::pDeleteClients))
    {
        MessageDenied() ;
        return;
    }

    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";

    vector <stClient> DataClients = LoadDataFormFile() ;
    string AccountNumber = ReadClientAccountNumber() ;
    DeleteClientByAccountNumber(AccountNumber , DataClients) ;
}

void DeleteUser1()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete User Screen";
    cout << "\n-----------------------------------\n";

    vector <stUser> DataUsers = LoadDataUsersFormFile() ;
    string Username ;
    cout << "Enter username? ";
    getline(cin >> ws , Username) ;
    DeleteUserByUsername(Username,DataUsers);
}

stClient ChangeInfoClient(string AccountNumber)
{
    stClient Client ;
    Client.AccountNumber = AccountNumber ;

    cout << "Enter PIN code? " ;
    getline(cin >> ws , Client.PINcode) ;

    cout << "Enter Name? " ;
    getline(cin >> ws , Client.Name) ;

    cout << "Enter Phone? " ;
    getline(cin >> ws ,Client.Phone);

    cout << "Enter Balance? " ;
    cin >> Client.AccountBalance ;

    return Client ;
}

stUser ChangeInfoUser(string Username)
{
    stUser user ;
    user.Username = Username ;

    cout << "Enter Password? " ;
    getline(cin >> ws , user.Password) ;

    user.Permissions = ReadPermissions() ;

    return user ;
}

void UpdateClientByAccountNumber(string AccountNumber ,vector <stClient> & DataClients)
{
    stClient Client ;
    char Answer = 'n' ;
    if(FindClientAndGetHisInfo(DataClients, AccountNumber, Client))
    {
        PrintClientCard(Client) ;

        cout << "Are you sure you want to update this client? [y/n]? " ;
        cin >> Answer;

        if(Answer == 'y' || Answer == 'Y')
        {
            for(stClient & c : DataClients)
            {
                if(c.AccountNumber == AccountNumber)
                {
                    c = ChangeInfoClient(AccountNumber) ;
                    break ;
                }
            }

            SaveChangesOnFile(DataClients) ;
            cout << "\nClient updated Successfully" << endl ;
        }

    }
    else
    {
        cout << "Client with Account Number [" << AccountNumber << "] is not found!" << endl ;
    }
}

void UpdateUserByUsername(string Username , vector <stUser> & DataUsers)
{
    char Answer = 'n' ;
    stUser User ;
    if(FindUserAndGetHisInfo(DataUsers, User , Username))
    {
        PrintUserCard(User) ;

        cout << "Are you sure you want to update this user? [y/n]? " ;
        cin >> Answer;

        if(Answer == 'y' || Answer == 'Y')
        {
            for(stUser & c : DataUsers)
            {
                if(c.Username == Username)
                {
                    c = ChangeInfoUser(Username) ;
                    break ;
                }
            }

            SaveChangesOnFile_Users(DataUsers) ;
            cout << "\nUser updated Successfully" << endl ;
        }

    }
    else
    {
        cout << "User with Account Number [" << Username << "] is not found!" << endl ;
    }
}

void FindClientByAccountNumber()
{

    if(!CheckAccessPermission(enMainMenuPermissions::pFindClients))
    {
        MessageDenied() ;
        return;
    }
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";

    vector <stClient> DataClients = LoadDataFormFile() ;
    string AccountNumber = ReadClientAccountNumber() ;

    stClient Client ;
    if(FindClientAndGetHisInfo(DataClients, AccountNumber, Client))
    {
        PrintClientCard(Client) ;
    }
    else
    {
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";
    }
}

void FindUserByUsername()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n-----------------------------------\n";

    vector <stUser> DataUsers = LoadDataUsersFormFile() ;
    string Username ;
    cout << "Enter username? " ;
    getline(cin >> ws , Username) ;

    stUser User ;
    if(FindUserAndGetHisInfo(DataUsers, User , Username))
    {
        PrintUserCard(User) ;
    }
    else
    {
        cout << "\nUser with username [" << Username << "] is not found!";
    }
}

void UpdateInfoClient()
{
    if(!CheckAccessPermission(enMainMenuPermissions::pUpdateClients))
    {
        MessageDenied() ;
        return;
    }
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";


    vector <stClient> DataClients = LoadDataFormFile() ;
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber , DataClients) ;

}

void UpdateInfoUser()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate User Info Screen";
    cout << "\n-----------------------------------\n";

    vector <stUser> DataUsers = LoadDataUsersFormFile() ;
    string Username ;
    cout << "Enter username? " ;
    getline(cin >> ws , Username) ;
    UpdateUserByUsername(Username , DataUsers) ;

}

void GoToMainScreen()
{
    cout << "\n\nPress any key to go Main Menu...\n\n" ;
    PauseScreen() ;
    ShowMainMenu() ;
}

void  ShowTransactionsMenu() ;

void GoToTransactionsScreen()
{
    cout << "\n\nPress any key to go Transactions Menu...\n\n" ;
    PauseScreen() ;
    ShowTransactionsMenu() ;
}

void ShowManageUsers() ;

void GoToManageUsersScreen()
{
    cout << "\n\nPress any key to go Main Menu...\n\n" ;
    PauseScreen() ;
    ShowManageUsers() ;
}

void ShowLoginScreen() ;

void WhatIsChoice(enWhatChoose Answer)
{
    switch (Answer)
    {
        case enWhatChoose::Show :
            ClearScreen() ;
            PrintListDataClients() ;
            GoToMainScreen() ;
            break;

        case enWhatChoose::Add :
            ClearScreen() ;
            AddNewClient() ;
            GoToMainScreen() ;
            break;

        case enWhatChoose::Delete :
            ClearScreen() ;
            DeleteClient() ;
            GoToMainScreen() ;
            break;

        case enWhatChoose::Update :
            ClearScreen() ;
            UpdateInfoClient() ;
            GoToMainScreen() ;
            break;

        case enWhatChoose::Find :
            ClearScreen() ;
            FindClientByAccountNumber() ;
            GoToMainScreen() ;
            break;

        case enWhatChoose::Transactions :
            ClearScreen() ;
            ShowTransactionsMenu() ;
            break;

        case enWhatChoose::ManageUsers :
            ClearScreen() ;
            ShowManageUsers() ;
            break;

        case enWhatChoose::logout :
            ClearScreen() ;
            ShowLoginScreen() ;
            break;
    }
}

void WhatIsChoiceManageUsers(enWhatChooseManageUsers Answer)
{
    switch (Answer)
    {
        case enWhatChooseManageUsers::ShowListUsers :
            ClearScreen() ;
            PrintListDataUsers() ;
            GoToManageUsersScreen() ;
            break;

        case enWhatChooseManageUsers::AddUser :
            ClearScreen() ;
            AddNewUser() ;
            GoToManageUsersScreen() ;
            break;

        case enWhatChooseManageUsers::DeleteUser :
            ClearScreen() ;
            DeleteUser1() ;
            GoToManageUsersScreen() ;
            break;

        case enWhatChooseManageUsers::UpdateUser :
            ClearScreen() ;
            UpdateInfoUser() ;
            GoToManageUsersScreen() ;
            break;

        case enWhatChooseManageUsers::FindUser :
            ClearScreen() ;
            FindUserByUsername() ;
            GoToManageUsersScreen() ;
            break;

        case enWhatChooseManageUsers::MainMenu :
            ShowMainMenu() ;
            break;
    }
}

int ReadChoice(string Message)
{
    int Answer ;
    cout << Message ;
    cin >> Answer ;
    return Answer ;
}

void ShowManageUsers()
{
    if(!CheckAccessPermission(enMainMenuPermissions::pManageUsers))
    {
        MessageDenied() ;
        GoToMainScreen() ;
        return;
    }
    ClearScreen() ;
    cout << "====================================================" << endl ;
    cout << "\t\tManage Users Screen" << endl ;
    cout << "====================================================" << endl ;

    cout << "\t[1] List Users." << endl ;
    cout << "\t[2] Add New User." << endl ;
    cout << "\t[3] Delete User." << endl ;
    cout << "\t[4] Update User." << endl ;
    cout << "\t[5] Find User." << endl ;
    cout << "\t[6] Main Menu." << endl ;
    cout << "====================================================" << endl ;
    WhatIsChoiceManageUsers((enWhatChooseManageUsers)ReadChoice("Choose what do you want to do? [1 to 6]? ")) ;
}

void DepositOrWithdraw(vector <stClient> & DataClients , string AccountNumber , double Amount)
{

    char Answer = 'n' ;
    cout << "Are you sure you want to do this transaction? [y/n]? " ;
    cin >> Answer ;

    stClient Client ;

    if(Answer == 'Y' || Answer == 'y')
    {
        for(stClient & c : DataClients)
        {
            if(c.AccountNumber == AccountNumber)
            {
                c.AccountBalance += Amount ;
                SaveChangesOnFile(DataClients) ;
                cout << "\nDone Successful, now balance is: " << c.AccountBalance << endl ;
                break ;
            }
        }
    }
}

void Deposit()
{
    cout << "====================================================" << endl ;
    cout << "\t\tDeposit Screen" << endl ;
    cout << "====================================================" << endl ;

    string AccountNumber = ReadClientAccountNumber() ;
    vector <stClient> DataClients = LoadDataFormFile() ;
    stClient Client ;
    while(!FindClientAndGetHisInfo(DataClients, AccountNumber, Client))
    {
        cout << "Client [" << AccountNumber << "] is Not exist , enter another Account Number? " ;
        getline(cin >> ws , AccountNumber) ;
    }

    PrintClientCard(Client) ;

    double Amount = 0 ;
    cout << "\nEnter how much you want add to this number? " ;
    cin >> Amount ;


    DepositOrWithdraw(DataClients , AccountNumber , Amount) ;
}

void Withdraw()
{
    cout << "====================================================" << endl ;
    cout << "\t\tWithdraw Screen" << endl ;
    cout << "====================================================" << endl ;

    string AccountNumber = ReadClientAccountNumber() ;
    vector <stClient> DataClients = LoadDataFormFile() ;
    stClient Client ;
    while(!FindClientAndGetHisInfo(DataClients, AccountNumber, Client))
    {
        cout << "Client [" << AccountNumber << "] is Not exist , enter another Account Number? " ;
        getline(cin >> ws , AccountNumber) ;
    }

    PrintClientCard(Client) ;

    double Amount = 0 ;
    cout << "\nEnter how much you want withdraw to this number? " ;
    cin >> Amount ;

    while(Amount > Client.AccountBalance)
    {
        cout << "sorry , you can't withdraw this , maximum number you can withdraw is : [" << Client.AccountBalance << "]" << endl ;
        cout << "Please enter another amount? " ;
        cin >> Amount ;
    }

    DepositOrWithdraw(DataClients , AccountNumber , Amount * -1) ;
}

void PrintDataTotalBalances(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;

    cout << "| " << setw(40) << left << Client.Name ;

    cout << "| " << setw(15) << left << Client.AccountBalance ;
}

void PrintTotalBalances()
{
    vector <stClient> DataClients = LoadDataFormFile() ;
    cout << "\t\t\tClient List (" << DataClients.size() << ") Client(s)." << endl ;
    cout << "__________________________________________________________________________________" << endl ;
    cout << "| " << setw(15) << left << "Account Number" ;
    cout << "| " << setw(40) << left << "Client Name" ;
    cout << "| " << setw(15) << left << "Balance" ;
    cout << "\n__________________________________________________________________________________" << endl ;

    double TotalSum = 0 ;
    if(DataClients.size() == 0)
        cout << "\t\t\tNo Clients Available In the System!";
    else
        for(stClient c : DataClients)
        {
            PrintDataTotalBalances(c) ;
            TotalSum += c.AccountBalance ;
            cout << endl ;
        }

    cout << "\t\t\tTotal Balances = " << TotalSum ;
    cout << "\n__________________________________________________________________________________\n" << endl ;

}

void WhatIsChoiceTransaction(enWhatChooseTransaction Answer)
{
    switch (Answer)
    {
        case enWhatChooseTransaction::Deposit1 :
            ClearScreen() ;

            Deposit() ;
            GoToTransactionsScreen() ;
            break;

        case enWhatChooseTransaction::Withdraw1:
            ClearScreen() ;

            Withdraw() ;
            GoToTransactionsScreen() ;
            break;

        case enWhatChooseTransaction::TotalBalances :
            ClearScreen() ;
            PrintTotalBalances() ;
            GoToTransactionsScreen() ;
            break;

        case enWhatChooseTransaction::ShowMainMenu1 :
            ShowMainMenu() ;
            break;

    }
}

void ShowMainMenu()
{
    ClearScreen() ;
    cout << "====================================================" << endl ;
    cout << "\t\tMain Menu Screen" << endl ;
    cout << "====================================================" << endl ;

    cout << "\t[1] Show Client List." << endl ;
    cout << "\t[2] Add New Client." << endl ;
    cout << "\t[3] Delete Client." << endl ;
    cout << "\t[4] Update Client." << endl ;
    cout << "\t[5] Find Client." << endl ;
    cout << "\t[6] Transactions." << endl ;
    cout << "\t[7] Manage Users." << endl ;
    cout << "\t[8] logout." << endl ;
    cout << "====================================================" << endl ;
    WhatIsChoice((enWhatChoose)ReadChoice("Choose what do you want to do? [1 to 8]? ")) ;

}

void ShowTransactionsMenu()
{
    if(!CheckAccessPermission(enMainMenuPermissions::pListClients))
    {
        MessageDenied() ;
        GoToMainScreen() ;
        return;
    }
    ClearScreen() ;
    cout << "====================================================" << endl ;
    cout << "\t\tMain Transactions Screen" << endl ;
    cout << "====================================================" << endl ;

    cout << "\t[1] Deposit." << endl ;
    cout << "\t[2] Withdraw." << endl ;
    cout << "\t[3] Total Balances." << endl ;
    cout << "\t[4] Main Menu." << endl ;
    cout << "====================================================" << endl ;
    WhatIsChoiceTransaction((enWhatChooseTransaction)ReadChoice("Choose what do you want to do? [1 to 4]? ")) ;
}

bool CheckLongin(string Username , string Password)
{
    if(FindUserForLoginOperation(Username , Password , CurrentUser))
        return true ;
    else
        return false ;
}

void ShowLoginScreen()
{
    bool LoginOrNo = false ;
    string Username , Password ;
    do
    {
        ClearScreen() ;
        cout << "====================================================" << endl ;
        cout << "\t\tLogin Screen" << endl ;
        cout << "====================================================" << endl ;

        if(LoginOrNo)
        cout << "Invalid username/password!" << endl  ;

        cout << "\nEnter Username? " ;
        getline(cin >> ws , Username) ;

        cout << "Enter Password? " ;
        getline(cin >> ws , Password) ;

        LoginOrNo = !CheckLongin(Username, Password);
    }
    while(LoginOrNo) ;

    ShowMainMenu() ;

}

int main()
{
    ShowLoginScreen() ;

    return 0;
}
