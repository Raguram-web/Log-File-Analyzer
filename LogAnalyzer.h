
#ifndef LOGANALYZER_H
#define LOGANALYZER_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include "LogEntry.h"

using namespace std;

class LogAnalyzer
{
private:

    vector<LogEntry> logs;
    map<string, int> levelFrequency;
    unordered_map<string, int> ipFrequency;
    multimap<string, LogEntry> logsByTimestamp;

public:

    bool loadFile(string filename);
    void displayTotalLogs();
    void displayLevelFrequency();
    void displayTopIPs();
    void displayErrorLogs();
    void searchKeyword(string keyword);
    void countRequestsInWindow(string startTime,string endTime);
    void displayAllLogs();
};

#endif

