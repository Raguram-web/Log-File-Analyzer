
#include "LogAnalyzer.h"
#include <algorithm>

// Function 1: Read and store log entries
bool LogAnalyzer::loadFile(string filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error opening file!\n";
        return false;
    }

    logs.clear();
    levelFrequency.clear();
    ipFrequency.clear();
    logsByTimestamp.clear();

    string line;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        istringstream iss(line);

        LogEntry entry;

        string date, time;

        // Extract timestamp, level and IP
        if (!(iss >> date >> time >> entry.level >> entry.ip))
        {
            cout << "Invalid log entry skipped\n";
            continue;
        }
        entry.timestamp = date + " " + time;
        getline(iss >> ws, entry.message);

        if (entry.message.empty())
            continue;
        logs.push_back(entry);

        // Count log levels
        levelFrequency[entry.level]++;

        // Count IP addresses
        ipFrequency[entry.ip]++;

        // Store according to timestamp
        logsByTimestamp.insert(
            {entry.timestamp, entry}
        );
    }

    file.close();

    cout << "Log file loaded successfully!\n";

    return true;
}


// Function 2: Display total logs
void LogAnalyzer::displayTotalLogs()
{
    cout << "\nTotal logs: " << logs.size() << endl;
}


// Function 3: Log level frequency
void LogAnalyzer::displayLevelFrequency()
{
    cout << "\nLog Level Frequency:\n";

    for (auto it = levelFrequency.begin();
         it != levelFrequency.end(); it++)
    {
        cout << it->first << " : "<< it->second << endl;
    }
}


// Function 4: Display top 3 IP addresses
void LogAnalyzer::displayTopIPs()
{
    cout << "\nTop 3 IP Addresses:\n";

    vector<pair<string, int>> temp(
        ipFrequency.begin(),
        ipFrequency.end()
    );

    sort(temp.begin(), temp.end(),
         [](const pair<string, int>& a,
            const pair<string, int>& b)
         {
             if (a.second != b.second)
                 return a.second > b.second;

             return a.first < b.first;
         });

    int count = min(3, (int)temp.size());

    for (int i = 0; i < count; i++)
    {
        cout << temp[i].first << " -> " << temp[i].second << " requests" << endl;
    }
}


// Function 5: Display ERROR logs
void LogAnalyzer::displayErrorLogs()
{
    cout << "\nError Logs:\n";

    bool found = false;

    for (auto it = logs.begin();
         it != logs.end(); it++)
    {
        if (it->level == "ERROR")
        {
            cout << it->timestamp << " " << it->level << " "<< it->ip << " "<< it->message << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No ERROR logs found\n";
}


// Function 6: Search keyword
void LogAnalyzer::searchKeyword(string keyword)
{
    cout << "\nSearch Results:\n";

    bool found = false;

    for (auto it = logs.begin();
         it != logs.end(); it++)
    {
        if (it->message.find(keyword)
            != string::npos)
        {
            cout << it->timestamp << " "<< it->level << " "<< it->ip << " " << it->message << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No matching records found\n";
}


// Function 7: Requests within time window
void LogAnalyzer::countRequestsInWindow(
    string startTime, string endTime)
{
    if (startTime > endTime)
    {
        cout << "Invalid time interval!\n";
        return;
    }

    int count = 0;

    for (auto it = logsByTimestamp.begin();
         it != logsByTimestamp.end(); it++)
    {
        if (it->first >= startTime &&
            it->first <= endTime)
        {
            count++;
        }
    }

    cout << "\nRequests between "<< startTime << " and "<< endTime << " = "<< count << endl;
}


// Function 8: Display all logs
void LogAnalyzer::displayAllLogs()
{
    cout << "\nAll Log Entries:\n";

    for (auto it = logs.begin();
         it != logs.end(); it++)
    {
        cout << it->timestamp << " "<< it->level << " "<< it->ip << " "<< it->message << endl;
    }
}

