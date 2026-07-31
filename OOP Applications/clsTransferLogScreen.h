#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
#include <vector>
#include <string>

using namespace std;

class clsTransferLogScreen : protected clsScreen {


    static void  _PrintTransferLogLine(clsBankClient::stTransferLogData TransferLogData ) {

        cout << "\t| " << left << setw(25) << TransferLogData.DateAndTime;
        cout << "| " << left << setw(13) << TransferLogData.SenderAccountNumber;
        cout << "| " << left << setw(13) << TransferLogData.RecipientAccountNumber;
        cout << "| " << left << setw(13) << TransferLogData.TransferredBalance;
        cout << "| " << left << setw(13) << TransferLogData.SenderNewBalance;
        cout << "| " << left << setw(13) << TransferLogData.RecipientNewBalance;
        cout << "| " << left << setw(14) << TransferLogData.Username;
        cout << "\n";

    }

public:

	static void ShowTransferLogScreen() {

        vector <clsBankClient::stTransferLogData> vTransferLogRecords = clsBankClient::GetAllTransferLogRecords();

        string SubTitle = "\t\t  (" + to_string(vTransferLogRecords.size()) + ") Record(s).";

        _DrawScreenHeader("\t  Transfer Log List Screen", SubTitle);

        cout << "\t--------------------------------------------------------------------------------------------------------------\n";
        cout << "\t| " << left << setw(25) << "Data / Time";
        cout << "| " << left << setw(13) << "S.Acc";
        cout << "| " << left << setw(13) << "S.Rec";
        cout << "| " << left << setw(13) << "Amount";
        cout << "| " << left << setw(13) << "S.Balance \"N\"";
        cout << "| " << left << setw(13) << "R.Balance \"N\"";
        cout << "| " << left << setw(14) << "User";
        cout << "\t--------------------------------------------------------------------------------------------------------------\n";

        if (vTransferLogRecords.size() == 0) {
            cout << "\t\t\t\t No Records avaliable in the system." << endl;
        }

        for (clsBankClient::stTransferLogData C : vTransferLogRecords) {
            _PrintTransferLogLine(C);
        }

        cout << "\t--------------------------------------------------------------------------------------------------------------\n\n";

	}
};

