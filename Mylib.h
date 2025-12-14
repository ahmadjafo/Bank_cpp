#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;
const string ClientsFileName = "F.txt";
namespace MyZeroClients
{
    struct sClientZeroInfo
    {
        string AccountNumber;
        string PinCode;
        string Name;
        string PhoneNumber;
        double AccountBalance = 0;
        bool MarkForDelete = false;
    };



    vector<string> SplitString(string St1, string delim);
    sClientZeroInfo ConvertLineToRecord(string strClientInfoLine, string Seperator = "#//#")
    {
        sClientZeroInfo Client;
        vector<string>vClientData;

        vClientData = SplitString(strClientInfoLine, Seperator);

        Client.AccountNumber = vClientData[0];
        Client.PinCode = vClientData[1];
        Client.Name = vClientData[2];
        Client.PhoneNumber = vClientData[3];
        Client.AccountBalance = stod(vClientData[4]);

        return Client;
    }

    bool ClientExistByAccountNumber(string AccountNumber, string ClientsFile)
    {
        fstream Myfile;
        vector <sClientZeroInfo> vClient;
        Myfile.open(ClientsFile, ios::in);
        if (Myfile.is_open())
        {
            string Line;
            sClientZeroInfo Client;
            while (getline(Myfile, Line))
            {
                Client = ConvertLineToRecord(Line);

                if (Client.AccountNumber == AccountNumber)
                {
                    Myfile.close();
                    return true;
                }
                vClient.push_back(Client);

            }


            Myfile.close();

        }

        return false;
    }
    sClientZeroInfo ReadNewClientInfo(sClientZeroInfo& ClientInfo)
    {

        cout << "Enter Account Number \n";
        cout << "\nEnter an account number? ";
        getline(cin >> ws, ClientInfo.AccountNumber);
        while (ClientExistByAccountNumber(ClientInfo.AccountNumber, ClientsFileName))
        {
            cout << "Client with [" << ClientInfo.AccountNumber << "] already exsits, Enter another Account Number ";
            getline(cin >> ws, ClientInfo.AccountNumber);

        }

        cout << "\nPlease Enter Client Data:\n\n";



        cout << "\nEnter PinCode? ";
        getline(cin, ClientInfo.PinCode);

        cout << "\nEnter Name? ";
        getline(cin, ClientInfo.Name);

        cout << "\nEnter Phone? ";
        getline(cin, ClientInfo.PhoneNumber);

        cout << "\nEnter AccountBalance? ";
        cin >> ClientInfo.AccountBalance;

        return ClientInfo;
    }







    vector<string> SplitString(string St1, string delim)
    {
        vector <string> vString;
        int Pos = 0;
        string sWord;
        while ((Pos = St1.find(delim)) != string::npos)
        {
            sWord = St1.substr(0, Pos);
            if (sWord != "")
            {
                vString.push_back(sWord);
            }
            St1.erase(0, Pos + delim.length());
        }
        if (St1 != "")
        {
            vString.push_back(St1);
        }
        return vString;
    }





    string ConvertRecordToLine(sClientZeroInfo Client, string Sprator = "#//#")
    {
        string stClientRecord = "";
        stClientRecord += Client.AccountNumber + Sprator;
        stClientRecord += Client.PinCode + Sprator;
        stClientRecord += Client.Name + Sprator;
        stClientRecord += Client.PhoneNumber + Sprator;
        stClientRecord += to_string(Client.AccountBalance);
        return stClientRecord;


    }




    vector<sClientZeroInfo> LoadClientsDataFormFile(string ClientFile)
    {


        vector<sClientZeroInfo> vClients;

        fstream MyFile;

        MyFile.open(ClientFile, ios::in);


        if (MyFile.is_open())
        {
            string Line;
            sClientZeroInfo Client;

            while (getline(MyFile, Line))
            {

                Client = ConvertLineToRecord(Line);
                vClients.push_back(Client);
            }
            MyFile.close();
        }

        return vClients;
    }





    void PrintClientRecord(sClientZeroInfo Client) {
        cout << "| " << setw(15) << left << Client.AccountNumber;
        cout << "| " << setw(10) << left << Client.PinCode;
        cout << "| " << setw(40) << left << Client.Name;
        cout << "| " << setw(12) << left << Client.PhoneNumber;
        cout << "| " << setw(12) << left << Client.AccountBalance;
    }





    void SaveClientDataToFile(string FileName, string stDataLine)
    {
        fstream MyFile;

        MyFile.open(FileName, ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }


    vector <sClientZeroInfo> SaveClientsDataToFile(string FileName, vector<sClientZeroInfo>  vClients)
    {
        fstream MyFile;

        MyFile.open(FileName, ios::out);

        if (MyFile.is_open())
        {
            for (sClientZeroInfo B : vClients)
            {
                string DataLine = "";
                if (B.MarkForDelete == false)
                {
                    DataLine = ConvertRecordToLine(B);
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }

        return vClients;

    }


    void AddNewClient()
    {
        sClientZeroInfo Client;

        Client = ReadNewClientInfo(Client);
        SaveClientDataToFile(ClientsFileName, ConvertRecordToLine(Client));

    }



    void AddClients()
    {
        char AddMore = 'y';

        do
        {




            cout << "Adding New Client:\n\n";

            AddNewClient();

            cout << "\nClient added successfully,do you want to add more clients (Y or N) ?";
            cin >> AddMore;

        } while (toupper(AddMore) == 'Y');


    }





    void PrintAllClientsData(vector<sClientZeroInfo>& vClients)
    {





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
        for (sClientZeroInfo Client : vClients) {
            PrintClientRecord(Client);
            cout << endl;
        }
        cout << "\n________________________________________________________________________________________";
        cout << "_________\n" << endl;

    }



    void PrintClientCard(sClientZeroInfo& ClientInfo)
    {
        cout << "\nThe following are the client details:\n\n";

        cout << "\nAccountNumber   : " << ClientInfo.AccountNumber << endl;
        cout << "\npin Code        : " << ClientInfo.PinCode << endl;
        cout << "\nName            : " << ClientInfo.Name << endl;
        cout << "\nPhone           : " << ClientInfo.PhoneNumber << endl;
        cout << "\nAccount Balance : " << ClientInfo.AccountBalance << endl;

    }


    string ReadClientAccountNumber()
    {
        string AccountNumber = "";

        cout << "\nPlease enter an account number ?";
        cin >> AccountNumber;

        return AccountNumber;
    }




    bool FindClientAccountNumber(string AccountNumber, vector<sClientZeroInfo>  vClients, sClientZeroInfo& Client)
    {
        


        for (sClientZeroInfo B : vClients)
        {
            if (B.AccountNumber == AccountNumber)
            {
                Client = B;
                return true;
            }
        }

        return false;
    }



    bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClientZeroInfo>& vClients)
    {
        for (sClientZeroInfo& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.MarkForDelete = true;
                return true;
            }
        }
        return false;
    }





    bool DeleteClientByAccountNumber(string AccountNumber, vector<sClientZeroInfo>& vClients)
    {


        sClientZeroInfo Client;
        char Answer = 'n';

        if (FindClientAccountNumber(AccountNumber, vClients, Client))
        {

            PrintClientCard(Client);


            cout << "\nAre you sure that you want to delete this Client\n";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {

                MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
                SaveClientsDataToFile(ClientsFileName, vClients);

                vClients = LoadClientsDataFormFile(ClientsFileName);

                cout << "\nClient deleted Successfully\n";

                return true;
            }
            else
            {
                cout << "\nClient was not deleted.\n";
            }
        }
        else
        {
            cout << "\nClient with Account Number (" << AccountNumber << ") is Not found !\n\n";
            return false;
        }

    }




    sClientZeroInfo ChangeClientRecord(string AccountNumber)
    {
        sClientZeroInfo ClientInfo;

        ClientInfo.AccountNumber = AccountNumber;

        cout << "\nEnter PinCode?";
        getline(cin >> ws, ClientInfo.PinCode);

        cout << "\nEnter Name?";
        getline(cin, ClientInfo.Name);

        cout << "\nEnter Phone?";
        getline(cin, ClientInfo.PhoneNumber);

        cout << "\nEnter AccountBalance?";
        cin >> ClientInfo.AccountBalance;


        return ClientInfo;

    }

    bool UpdateClientByAccountNumber(string AccountNumber, vector<sClientZeroInfo>& Clients)
    {
        
        sClientZeroInfo Client;
        char Answer = 'n';

        if (FindClientAccountNumber(AccountNumber, Clients, Client))
        {
            PrintClientCard(Client);

            cout << "\nAre you sure that you want to update this Client? (Y or N)?";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {

                for (sClientZeroInfo& C : Clients)
                {
                    if (C.AccountNumber == AccountNumber)
                    {
                        C = ChangeClientRecord(AccountNumber);
                        break;
                    }
                }

                SaveClientsDataToFile(ClientsFileName, Clients);

                cout << "\nClient Updated Successfully\n";
                return true;
            }
            else
            {
                cout << "\nClient was not Updated.\n";
                return false;
            }

        }
        else
        {
            cout << "\nClient with Account Number (" << AccountNumber << ") is Not found !\n\n";
            return false;

        }
    }





    


    bool DepositBalanceByAccountNumber(string AccountNumber, double Amount, vector <sClientZeroInfo>& vClients)
    {
        char Answer = 'n';
        cout << "\n\n Are you sure you want performe this transeaction ? Y/N ?";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (sClientZeroInfo& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C.AccountBalance += Amount;
                    SaveClientsDataToFile(ClientsFileName, vClients);
                    cout << "\n\n Done Succeffuly. New blance is " << C.AccountBalance;
                    return true;

                }
            }

            return false;
        }
    }




    

    

}




