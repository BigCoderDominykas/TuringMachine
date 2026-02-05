#include <iostream>
#include <fstream>
#include <vector>
//#include <conio.h>

using namespace std;

struct Rule { string currentState{}, newState{}; char currentSymbol1{}, currentSymbol2{}, newSymbol1{}, newSymbol2{}, dir1{}, dir2{}; };

void Print(vector<char> tape, string state, char symbol, int headPos)
{
    for (int i = 0; i < tape.size(); i++)
        cout << tape[i];
    cout << " | state: " + state + " ; symbol: " + symbol << endl;
    for (int i = 0; i < headPos; i++)
        cout << ' ';
    cout << '^' << endl;
};

int main(int argc, char* argv[])
{
    int tapeAmount, headPos1, headPos2 = 0, tapeSizeLimit = 200;
    char symbol1 = ' ', symbol2 = ' ';
    string state = "0", testInput;
    vector<string> haltStates;
    vector<char> tape1, tape2;
    vector<Rule> rules;
    bool isStopped = false, hasFoundNewState = false;

    /*if (argc == 1)
    {
        cout << "No turing machine file specified." << endl;
        return 0;
    }*/
    
    // Reading file
    //ifstream file(argv[1]);
    ifstream file("3.txt");
    if (!file)
    {
        cout << "Unable to open file." << endl;
        return 0;
    }
    file >> tapeAmount;
    if (tapeAmount != 1 && tapeAmount != 2)
    {
        cout << "Incorrect tape amount specified, the program supports either 1 or 2 tapes." << endl;
        return 0;
    }
    string tempInput;
    file >> tempInput;
    for (char& c : tempInput)
        tape1.push_back(c);
    if (tapeAmount > 1)
    {
        file >> tempInput;
        for (char& c : tempInput)
            tape2.push_back(c);
    }
    file >> headPos1;
    headPos1--;
    if (tapeAmount > 1)
    {
        file >> headPos2;
        headPos2--;
    }

    Rule tempRule;
    string tempCurrentSymbol, tempNewSymbol, tempDir;
    if (tapeAmount == 1)
    {
        while (file >> tempRule.currentState >> tempCurrentSymbol >> tempNewSymbol >> tempDir >> tempRule.newState)
        {
            tempRule.currentSymbol1 = tempCurrentSymbol[0];
            tempRule.newSymbol1 = tempNewSymbol[0];
            tempRule.dir1 = tempDir[0];
            rules.push_back(tempRule);
        }
    }
    else
    {
        string tempCurrentSymbol2, tempNewSymbol2, tempDir2;
        while (file >> tempRule.currentState >> tempCurrentSymbol >> tempCurrentSymbol2 >> tempNewSymbol >> tempNewSymbol2 >> tempDir >> tempDir2 >> tempRule.newState)
        {
            tempRule.currentSymbol1 = tempCurrentSymbol[0];
            tempRule.currentSymbol2 = tempCurrentSymbol2[0];

            tempRule.newSymbol1 = tempNewSymbol[0];
            tempRule.newSymbol2 = tempNewSymbol2[0];

            tempRule.dir1 = tempDir[0];
            tempRule.dir2 = tempDir2[0];
            rules.push_back(tempRule);
        }
    }
    file.close();

    // Finding halting state
    for (int i = 0; i < rules.size(); i++)
    {
        bool hasRule = false;
        for (int j = 0; j < rules.size(); j++)
        {
            if (rules[i].newState == rules[j].currentState)
                hasRule = true;
        }
        if (!hasRule)
            haltStates.push_back(rules[i].newState);
    }
    
    // Turing machine loop
    while (!isStopped)
    {
        for (int i = 0; i < haltStates.size(); i++)
            if (state == haltStates[i])
                break;

        // Expanding tape1
        if (headPos1 < 0)
        {
            tape1.insert(tape1.begin(), '_');
            headPos1 = 0;
        }
        if (headPos1 >= tape1.size())
        {
            tape1.push_back('_');
            headPos1 = tape1.size() - 1;
        }

        // Expanding tape2
        if (tapeAmount > 1)
        {
            if (headPos2 < 0)
            {
                tape2.insert(tape2.begin(), '_');
                headPos2 = 0;
            }
            if (headPos2 >= tape2.size())
            {
                tape2.push_back('_');
                headPos2 = tape2.size() - 1;
            }
        }

        if (tape1.size() > tapeSizeLimit || tape2.size() > tapeSizeLimit)
        {
            cout << "The machine has exceeded the tape limit of " << tapeSizeLimit << " characters." << endl;
            return 0;
        }

        // Executing rules
        symbol1 = tape1[headPos1];
        hasFoundNewState = false;
        if (tapeAmount == 1)
        {
            for (int i = 0; i < rules.size(); i++)
            {
                if (rules[i].currentState == state && rules[i].currentSymbol1 == symbol1)
                {
                    Print(tape1, state, symbol1, headPos1);
                    
                    tape1[headPos1] = rules[i].newSymbol1;
                    if (rules[i].dir1 == 'R') headPos1++;
                    else if (rules[i].dir1 == 'L') headPos1--;
                    else break;
                    state = rules[i].newState;

                    hasFoundNewState = true;
                    break;
                }
            }
        }
        else
        {
            symbol2 = tape2[headPos2];
            for (int i = 0; i < rules.size(); i++)
            {
                if (rules[i].currentState == state && rules[i].currentSymbol1 == symbol1 && rules[i].currentSymbol2 == symbol2)
                {
                    Print(tape1, state, symbol1, headPos1);
                    Print(tape2, state, symbol2, headPos2);
                    
                    tape1[headPos1] = rules[i].newSymbol1;
                    tape2[headPos2] = rules[i].newSymbol2;

                    if (rules[i].dir1 == 'R') headPos1++;
                    else if (rules[i].dir1 == 'L') headPos1--;
                    else break;
                    if (rules[i].dir2 == 'R') headPos2++;
                    else if (rules[i].dir2 == 'L') headPos2--;
                    else break;

                    state = rules[i].newState;

                    hasFoundNewState = true;
                    break;
                }
            }
        }

        // Stopping the machine
        if (!hasFoundNewState)
            isStopped = true;
        /*if (_kbhit())
        {
            char key = _getch();
            if (key == ' ')
            {
                cout << "The machine has been stopped by the user." << endl;
                return 0;
            }
        }*/
    }
    // Machine halting analysis
    hasFoundNewState = false; // Reusing a variable
    for (int i = 0; i < haltStates.size(); i++)
    {
        if (state == haltStates[i])
        {
            cout << "The machine halted because it reached a final state." << endl;
            hasFoundNewState = true;
            break;
        }
    }
    if (isStopped && !hasFoundNewState)
    {
        Print(tape1, state, symbol1, headPos1);
        if (tapeAmount > 1)
            Print(tape2, state, symbol2, headPos2);
        cout << "The machine halted because of an error." << endl;
        if (tapeAmount == 1)
            cout << "There is no rule for state '" + state + "' and symbol '" + symbol1 + "'.";
        else
            cout << "There is no rule for state '" + state + "' and symbols '" + symbol1 + "', '" + symbol2 + "'.";
    }
    return 0;
}
