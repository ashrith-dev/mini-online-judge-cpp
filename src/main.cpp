#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <queue>
#include <chrono>
#include <windows.h>
#include <unordered_map>
#include <unordered_set>

using namespace std;
 
bool compareOutput(const string &outPath, const string &expPath) {
    ifstream out(outPath);
    ifstream exp(expPath);

    string o, e;
    getline(out, o);
    getline(exp, e);

    out.close();
    exp.close();

    return o == e;
}
bool runWithTimeout(
    const string& command,
    double timeLimitSeconds,
    int& exitCode
) {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // Create the process
    if (!CreateProcessA(
            NULL,
            const_cast<char*>(command.c_str()),
            NULL,
            NULL,
            FALSE,
            CREATE_NO_WINDOW,
            NULL,
            NULL,
            &si,
            &pi)) {
        return false; // failed to start process
    }

    // Wait for process with timeout
    DWORD waitResult = WaitForSingleObject(
        pi.hProcess,
        (DWORD)(timeLimitSeconds * 1000)
    );

    if (waitResult == WAIT_TIMEOUT) {
        // Time limit exceeded → kill process
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return false; // TLE
    }

    // Process finished within time
    GetExitCodeProcess(pi.hProcess, (LPDWORD)&exitCode);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return true; // finished in time
}
string normalizeCode(const string& filePath) {
    ifstream fin(filePath);
    string line, result;

    while (getline(fin, line)) {
        // remove spaces and tabs
        for (char c : line) {
            if (!isspace(c)) {
                result += c;
            }
        }
    }

    fin.close();
    return result;
}
size_t generateFingerprint(const string& normalizedCode) {
    hash<string> hasher;
    return hasher(normalizedCode);
}
   unordered_map<size_t, string> fingerprintOwner;
vector<string> tokenizeCode(const string& normalizedCode) {
    vector<string> tokens;
    string current;

    for (char c : normalizedCode) {
        if (isalnum(c) || c == '_') {
            current += c;
        } else {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}
double computeSimilarityPercentage(
    const vector<string>& tokensA,
    const vector<string>& tokensB
) {
    unordered_set<string> setA(tokensA.begin(), tokensA.end());
    unordered_set<string> setB(tokensB.begin(), tokensB.end());

    int common = 0;
    for (const auto& token : setA) {
        if (setB.count(token)) {
            common++;
        }
    }

    int totalUnique = setA.size() + setB.size() - common;

    if (totalUnique == 0) return 0.0;

    return (double(common) / totalUnique) * 100.0;
}
unordered_map<string, vector<string>> submissionTokens;

    void judgeSubmission(const string& submissionPath) {
const double TIME_LIMIT_SECONDS = 1.0; 


    cout << "\nJudging Submission: " << submissionPath << endl;

    // --- Plagiarism detection ---
// --- Plagiarism Detection with Percentage ---
string codePath = submissionPath + "\\solution.cpp";
string normalized = normalizeCode(codePath);
vector<string> tokens = tokenizeCode(normalized);

const double PLAGIARISM_THRESHOLD = 85.0; // percentage

for (const auto& entry : submissionTokens) {
    const string& otherSubmission = entry.first;
    const vector<string>& otherTokens = entry.second;

    double similarity = computeSimilarityPercentage(tokens, otherTokens);

    cout << "Similarity with " << otherSubmission
         << ": " << similarity << "%" << endl;

    if (similarity >= PLAGIARISM_THRESHOLD) {
        cout << "Potential Plagiarism Detected ("
             << similarity << "% similar)" << endl;
    }
}

// store current submission tokens
submissionTokens[submissionPath] = tokens;


    bool RUN_ALL_TEST_CASES = true;

    cout << "Compiling user submission..." << endl;

    string compileCmd =
        "g++ " + submissionPath + "\\solution.cpp -o " +
        submissionPath + "\\solution.exe";

    int compileStatus = system(compileCmd.c_str());

    if (compileStatus != 0) {
        cout << "Compilation Error" << endl;
        return;
    }

    cout << "Compilation Successful" << endl;

    bool allPassed = true;
    int passedCount = 0;
    int failedCount = 0;

    int test = 1;

    while (true) {

        string inputPath =
            "problems/sample/test" + to_string(test) + "_input.txt";
        string expectedPath =
            "problems/sample/test" + to_string(test) + "_expected.txt";
        string outputPath =
            "problems/sample/output.txt";

        // stop if test case does not exist
        ifstream testFile(inputPath);
        if (!testFile.good()) {
            break;
        }
        testFile.close();

cout << "Running Test Case " << test << "..." << endl;

string command =
    "cmd.exe /c \"" +
    submissionPath + "\\solution.exe < " +
    inputPath + " > " + outputPath + "\"";

int exitCode = 0;

// TRUE TLE handling using Windows process control
bool finishedInTime = runWithTimeout(
    command,
    TIME_LIMIT_SECONDS,
    exitCode
);

if (!finishedInTime) {
    cout << "Test Case " << test << ": Time Limit Exceeded" << endl;

    cout << "\nSummary:" << endl;
    cout << "Passed: " << passedCount << endl;
    cout << "Failed: " << failedCount << endl;
    cout << "Final Verdict: Time Limit Exceeded" << endl;

    return;
}

if (exitCode != 0) {
    cout << "Runtime Error on test case " << test << endl;
    return;
}

        if (!compareOutput(outputPath, expectedPath)) {
            cout << "Test Case " << test << ": Failed" << endl;
            failedCount++;
            allPassed = false;

            if (!RUN_ALL_TEST_CASES) {
                break;
            }
        } else {
            cout << "Test Case " << test << ": Passed" << endl;
            passedCount++;
        }

        test++;
    }

    cout << "\nSummary:" << endl;
    cout << "Passed: " << passedCount << endl;
    cout << "Failed: " << failedCount << endl;

    if (allPassed) {
        cout << "Final Verdict: Accepted" << endl;
    } else {
        cout << "Final Verdict: Wrong Answer" << endl;
    }
}


int main() {

    queue<string> submissionQueue;

    
    system("dir /b /ad submissions > subs.txt");

    ifstream fin("subs.txt");
    string folder;

    while (getline(fin, folder)) {
        submissionQueue.push("submissions\\" + folder);
    }
    fin.close();

    cout << "\nDetected Submissions (FCFS Order):\n";
    queue<string> temp = submissionQueue;
    while (!temp.empty()) {
        cout << temp.front() << endl;
        temp.pop();
    }

    cout << "\nProcessing submissions in FCFS order...\n";

   
    while (!submissionQueue.empty()) {

        string subPath = submissionQueue.front();
        submissionQueue.pop();

        cout << "\nProcessing Submission: " << subPath << endl;

        judgeSubmission(subPath);
    }

    return 0;
}
