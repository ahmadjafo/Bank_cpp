
#include <iostream>
using namespace std;
#include "E://learnc++/Library/Mylib.h" ;
using namespace MyZeroClients;
#include <vector>
void GoBackTotranseactionsMenue();
void   GoBackToMainMenue();
void ShowTranseactionsScreen();
enum enChooseFromMainMenueSceen {enShowCleintList = 1 , enAddNewClient = 2 , enDeleteClient = 3 , enUpdateClient = 4 , enFindClient = 5 ,enTranseactions = 6 , enExit = 7 };
enum enChooseFromTranseactionsMenueScreen {enDeposit = 1 , enWithdraw = 2 , enTotalBalance = 3 , enMainMenue = 4 };


short ReadNumberForMainMenue()
{
    short Number; 
    cout << "\nChoose what do you want to do ? [1 to 6]";
    cin >> Number;
    return Number;
}
void GoBackTotranseactionsMenue()
{
    cout << "\nPress any key to go back to Transeaction Menue....";
    system("pause>0");
    system("cls");
    ShowTranseactionsScreen();
}


short ReadNumberForTranseActions()
{
    short Number;
    cout << "\nChoose what do you want to do ? [1 to 4]";
    cin >> Number;
    return Number;
}
void ShowTotalBlancesScreen()

{
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n________________________________________________________________________________________";
    cout << "_________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n________________________________________________________________________________________";
    cout << "_________\n" << endl;
    int Totalbalances = 0;
    for (sClientZeroInfo Client : vClients) {
        PrintClientRecord(Client);
        cout << endl;
        Totalbalances += Client.AccountBalance;
    }
    cout << "\n________________________________________________________________________________________";
    cout << "_________\n" << endl;
    cout << "\t\t\tTotala Blances = " << Totalbalances << endl;


}

void ShowDepositScreen()
{
    cout << "\n---------------------------------";
    cout << "\n\t Delete Clients Screen";
    cout << "\n---------------------------------";
    cout << endl;
    sClientZeroInfo Client;
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    while (!FindClientAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\n Client with  [" << AccountNumber << " ] does not exsist \n";
        AccountNumber = ReadClientAccountNumber();
    }
    PrintClientCard(Client);
    double Amount = 0;
    cout << "\nPlease enter deposit amount ?";
    cin >> Amount;
    DepositBalanceByAccountNumber(AccountNumber, Amount, vClients);
}
void ShowWithdrawScreen()
{
    sClientZeroInfo Client;
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    while (!FindClientAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\n Client with  [" << AccountNumber << " ] does not exsist \n";
        AccountNumber = ReadClientAccountNumber();
    }
    PrintClientCard(Client);
    double Amount = 0;
    cout << "\nPlease enter Withdraw amount ?";
    cin >> Amount;
    DepositBalanceByAccountNumber(AccountNumber, Amount * -1, vClients);
}

void PerformTranseactions(enChooseFromTranseactionsMenueScreen Choose)
{
    switch (Choose)
    {
    case enChooseFromTranseactionsMenueScreen::enDeposit :
    {
        system("cls");
        ShowDepositScreen();
        GoBackTotranseactionsMenue();
     
        break;
    }

    case enChooseFromTranseactionsMenueScreen::enTotalBalance:
    {
        system("cls");
        ShowTotalBlancesScreen();
        GoBackTotranseactionsMenue();
        
        break;
    }



    case enChooseFromTranseactionsMenueScreen::enWithdraw:
    {
        system("cls");
        ShowWithdrawScreen();
        GoBackTotranseactionsMenue();
        break;
    }



    case enChooseFromTranseactionsMenueScreen::enMainMenue:
    {
        system("cls");
        GoBackToMainMenue();
        break;
    }


    }
}

void ShowTranseactionsScreen()
{
   
    
        cout << "\n================================================";
        cout << "\n\t\t Transeactions Scrren";
        cout << "\n================================================";
        cout << "\n\t [1] Deposit.";
        cout << "\n\t [2] Withdraw.";
        cout << "\n\t [3] Total Balances";
        cout << "\n\t [4] Main Menue ";
        cout << "\n================================================";
        PerformTranseactions( (enChooseFromTranseactionsMenueScreen) ReadNumberForTranseActions());
            
           

    
 }

void ShowClientsListScrren()
{
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);
    PrintAllClientsData(vClients);
}
void ShowAddNewClientsScreen()
{
    cout << "\n------------------------------";
    cout << "\n\t Add Clients Screen";
    cout << "\n------------------------------";
    cout <<"\n\n";

    AddClients();
}
void ShowDeleteClientScreen()
{
    cout << "\n---------------------------------";
    cout << "\n\t Delete Clients Screen";
    cout << "\n---------------------------------";
    cout << "\n\n";
    string AccountNumber = ReadClientAccountNumber();
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);
    DeleteClientByAccountNumber(AccountNumber, vClients);
    

}
void ShowUpdateClientInfoScreen()
{
    cout << "\n------------------------------";
    cout << "\n\t Update Clients Screen";
    cout << "\n------------------------------";
    cout << "\n\n";
    string AccountNumber = ReadClientAccountNumber();
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);
    UpdateClientByAccountNumber(AccountNumber, vClients);
}
void ShowFindClientScreen()
{
    cout << "\n------------------------------";
    cout << "\n\t Find Clients Screen";
    cout << "\n------------------------------";
    sClientZeroInfo Client;
    string AccountNumber = ReadClientAccountNumber();
    vector <sClientZeroInfo> vClients = LoadClientsDataFormFile(ClientsFileName);
    if (FindClientAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
    }
    else
        cout << "The Client " << AccountNumber << "is no found " << endl;
}
void ShowExitScreen()
{
    cout << "\n------------------------------";
    cout << "\n\t End Program :-(";
    cout << "\n------------------------------";
    system("pause>0");
}
void PerformMainMenue(enChooseFromMainMenueSceen Choose)
{
    switch (Choose)
    {
    case enChooseFromMainMenueSceen::enShowCleintList:
    {
        system("cls");
        ShowClientsListScrren();
        GoBackToMainMenue();
        break;
    }

    case enChooseFromMainMenueSceen::enAddNewClient:
    {
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;

    }


    case enChooseFromMainMenueSceen::enDeleteClient:
    {
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;
    }

    case enChooseFromMainMenueSceen::enUpdateClient:
    {
        system("cls");
        ShowUpdateClientInfoScreen();
  
        GoBackToMainMenue();
        break;
    }



    case enChooseFromMainMenueSceen::enFindClient:
    {
        system("cls");
        ShowFindClientScreen();

        GoBackToMainMenue();
        break;
    }

    case enChooseFromMainMenueSceen::enTranseactions:
    {
        system("cls");
        ShowTranseactionsScreen();
        GoBackToMainMenue();
        break;
    }

    case enChooseFromMainMenueSceen::enExit: 
    {
        system("cls");
        ShowExitScreen();
    }

    }
}
void ShowMainMenueScrren()
{
    cout << "\n================================================";
    cout << "\n\t\t Main Menue Scrren";
    cout << "\n================================================";
    cout << "\n\t [1] Show Client List.";
    cout << "\n\t [2] Add New Client.";
    cout << "\n\t [3] Delete Client.";
    cout << "\n\t [4] Update Client Info.";
    cout << "\n\t [5] Find Client.";
    cout << "\n\t [6] Transeactipons .";
    cout << "\n\t [7] Exit";
    cout << "\n================================================";
    PerformMainMenue((enChooseFromMainMenueSceen)ReadNumberForMainMenue());

}
void GoBackToMainMenue()
{
    cout << "\nPress any key to go back to Maine Menue....";
    system("pause>0");
    
    system("cls");
    ShowMainMenueScrren();
}
int main()
{
    ShowMainMenueScrren();
}
void GoBackTotranseactionsMenue();
void   GoBackToMainMenue();


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
