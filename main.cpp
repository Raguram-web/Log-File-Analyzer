
#include <iostream>
#include <string>
#include "LogAnalyzer.h"

using namespace std;

int main()
{
    LogAnalyzer analyzer;

    if (!analyzer.loadFile("logfile.txt"))
    {
        return 1;
    }

    int choice;

    do
    {
        cout << "\n===== LOG FILE ANALYZER =====\n";

        cout << "1. Total Logs\n";
        cout << "2. Log Level Frequency\n";
        cout << "3. Top 3 IP Addresses\n";
        cout << "4. Display Error Logs\n";
        cout << "5. Search Keyword\n";
        cout << "6. Requests Per Time Window\n";
        cout << "7. Display All Logs\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                analyzer.displayTotalLogs();
                break;

            case 2:
                analyzer.displayLevelFrequency();
                break;

            case 3:
                analyzer.displayTopIPs();
                break;

            case 4:
                analyzer.displayErrorLogs();
                break;

            case 5:
            {
                string keyword;

                cout << "Enter keyword: ";

                cin >> ws;
                getline(cin, keyword);

                analyzer.searchKeyword(keyword);
                break;
            }

            case 6:
            {
                string startTime, endTime;

                string startDate, startClock;
                string endDate, endClock;

                cout << "Enter start date and time "
                     << "(YYYY-MM-DD HH:MM:SS): ";

                cin >> startDate >> startClock;

                cout << "Enter end date and time "
                     << "(YYYY-MM-DD HH:MM:SS): ";

                cin >> endDate >> endClock;

                startTime = startDate + " " + startClock;
                endTime = endDate + " " + endClock;

                analyzer.countRequestsInWindow(
                    startTime, endTime
                );

                break;
            }

            case 7:
                analyzer.displayAllLogs();
                break;

            case 0:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

