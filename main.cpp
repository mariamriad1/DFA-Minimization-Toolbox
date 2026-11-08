/* 
Malak Nour Elhussien        20230419 
Mariam Abdelmoneam Riad     20230654  
Mohanad Mohamed             20230429  
Nada Samir Hanafy           20230441  
Youssef Hesham              20230515  
*/ 
#include <iostream> 
#include <vector> 
#include <queue> 
#include <string> 
#include <algorithm> 
using namespace std; 
 
class DFA 
{ 
    int numStates = 0; 
    int numSymbols = 0; 
    bool hasInputError = false; 
 
    vector<char> symbolOfIndex; 
    vector<vector<int>> nextState; 
    vector<bool> isFinal; 
    vector<vector<bool>> equivalent; 
 
public: 
    void readData() 
    { 
        int numTransitions; 
        cin >> numStates >> numTransitions; 
 
        if (numStates <= 0 || numTransitions < 0) 
        { 
            cerr << "Error: Invalid number of states or transitions\n"; 
            hasInputError = true; 
            return; 
        } 
 
        vector<int> fromList(numTransitions); 
        vector<int> toList(numTransitions); 
        vector<char> symbolList(numTransitions); 
 
        vector<int> indexOfSymbol(256, -1); 
 
        for (int t = 0; t < numTransitions; t++) 
        { 
            cin >> fromList[t] >> toList[t] >> symbolList[t]; 
 
            unsigned char symbol = symbolList[t]; 
 
            if (indexOfSymbol[symbol] == -1) 
            { 
                indexOfSymbol[symbol] = symbolOfIndex.size(); 
                symbolOfIndex.push_back(symbolList[t]); 
            } 
        } 
 
        numSymbols = symbolOfIndex.size(); 
 
        nextState.assign(numStates, vector<int>(numSymbols, -1)); 
 
        for (int t = 0; t < numTransitions; t++) 
        { 
            int from = fromList[t]; 
            int to = toList[t]; 
 
            if (from < 0 || from >= numStates || 
                to < 0 || to >= numStates) 
            { 
                cerr << "Error: Transition uses an unknown state\n"; 
                hasInputError = true; 
                continue; 
            } 
 
            int symbol = indexOfSymbol[(unsigned char)symbolList[t]]; 
            nextState[from][symbol] = to; 
        } 
 
        int numFinal; 
        cin >> numFinal; 
 
        if (numFinal < 0) 
        { 
            cerr << "Error: Invalid number of final states\n"; 
            hasInputError = true; 
            return; 
        } 
 
        isFinal.assign(numStates, false); 
 
        for (int i = 0; i < numFinal; i++) 
        { 
            int finalState; 
            cin >> finalState; 
 
            if (finalState < 0 || finalState >= numStates) 
            { 
                cerr << "Error: Final state is not in the set of states\n"; 
                hasInputError = true; 
                continue; 
            } 
 
            isFinal[finalState] = true; 
        } 
    } 
 
    void addDeadStateIfNeeded() 
    { 
        if (hasInputError) 
            return; 
 
        bool missing = false; 
 
        for (int state = 0; state < numStates; state++) 
        { 
            for (int symbol = 0; symbol < numSymbols; symbol++) 
            { 
                if (nextState[state][symbol] == -1) 
                    missing = true; 
            } 
        } 
 
        if (!missing) 
            return; 
 
        int deadState = numStates; 
        numStates++; 
 
        nextState.push_back(vector<int>(numSymbols, deadState)); 
        isFinal.push_back(false); 
 
        for (int state = 0; state < deadState; state++) 
        { 
            for (int symbol = 0; symbol < numSymbols; symbol++) 
            { 
                if (nextState[state][symbol] == -1) 
                    nextState[state][symbol] = deadState; 
            } 
        } 
    } 
 
    bool valid()
    {
        if (hasInputError)
            return false;

        for (int state = 0; state < numStates; state++)
        {
            for (int symbol = 0; symbol < numSymbols; symbol++)
            {
                if (nextState[state][symbol] == -1)
                {
                    cerr << "Error: State " << state
                         << " has no transition on '"
                         << symbolOfIndex[symbol] << "'\n";

                    return false;
                }
            }
        }

        return true;
    }
 
    void initializeDistinguishabilityTable() 
    { 
        equivalent.assign( 
            numStates, 
            vector<bool>(numStates, true) 
        ); 
 
        for (int first = 0; first < numStates; first++) 
        { 
            for (int second = first + 1; second < numStates; second++) 
            { 
                if (isFinal[first] != isFinal[second]) 
                    equivalent[first][second] = false; 
            } 
        } 
    } 
 
    void printTable(const string& title) 
    { 
        if (numStates < 2) 
            return; 
 
        cout << "\n--- " << title << " ---\n"; 
 
        for (int row = 1; row < numStates; row++) 
        { 
            cout << "State " << row << " | "; 
 
            for (int column = 0; column < row; column++) 
            { 
                cout << (equivalent[column][row] ? " - " : " X ") << " "; 
            } 
 
            cout << "\n"; 
        } 
 
        cout << "        +"; 
 
        for (int column = 0; column < numStates - 1; column++) 
            cout << "---"; 
 
        cout << "\n          "; 
 
        for (int column = 0; column < numStates - 1; column++) 
            cout << " " << column << " "; 
 
        cout << "\n\n"; 
    } 
 
    void propagateDistinguishability() 
    { 
        vector<vector<vector<pair<int, int>>>> pairsThatLeadTo( 
            numStates, 
            vector<vector<pair<int, int>>>(numStates) 
        ); 
 
        for (int first = 0; first < numStates; first++) 
        { 
            for (int second = first + 1; second < numStates; second++) 
            { 
                for (int symbol = 0; symbol < numSymbols; symbol++) 
                { 
                    int targetOfFirst = nextState[first][symbol]; 
                    int targetOfSecond = nextState[second][symbol]; 
 
                    if (targetOfFirst == targetOfSecond) 
                        continue; 
 
                    int target1 = min(targetOfFirst, targetOfSecond); 
                    int target2 = max(targetOfFirst, targetOfSecond); 
 
                    pairsThatLeadTo[target1][target2].push_back({first, second}); 
                } 
            } 
        } 
 
        queue<pair<int, int>> newlyDistinguished; 
 
        for (int first = 0; first < numStates; first++) 
        { 
            for (int second = first + 1; second < numStates; second++) 
            { 
                if (!equivalent[first][second]) 
                    newlyDistinguished.push({first, second}); 
            } 
        } 
 
        while (!newlyDistinguished.empty()) 
        { 
            pair<int, int> currentPair = newlyDistinguished.front(); 
            newlyDistinguished.pop(); 
            int target1 = currentPair.first; 
            int target2 = currentPair.second; 
 
            vector<pair<int, int>>& dependents = pairsThatLeadTo[target1][target2]; 
 
            for (int i = 0; i < (int)dependents.size(); i++) 
            { 
                int first = dependents[i].first; 
                int second = dependents[i].second; 
 
                if (!equivalent[first][second]) 
                    continue; 
 
                equivalent[first][second] = false; 
                newlyDistinguished.push({first, second}); 
            } 
        } 
    } 
 
    vector<pair<int, int>> findEquivalentPairs() const 
    { 
        vector<pair<int, int>> pairs; 
 
        for (int first = 0; first < numStates; first++) 
        { 
            for (int second = first + 1; second < numStates; second++) 
            { 
                if (equivalent[first][second]) 
                { 
                    pairs.push_back({first, second}); 
                } 
            } 
        } 
 
        return pairs; 
    } 
 
    vector<vector<int>> buildEquivalentGroups() const 
    { 
        vector<vector<int>> groups; 
 
        vector<bool> assigned(numStates, false); 
 
        for (int state = 0; state < numStates; state++) 
        { 
            if (assigned[state]) 
                continue; 
 
            vector<int> group; 
 
            group.push_back(state); 
            assigned[state] = true; 
 
            for (int other = state + 1; other < numStates; other++) 
            { 
                if (equivalent[state][other]) 
                { 
                    group.push_back(other); 
                    assigned[other] = true; 
                } 
            } 
 
            groups.push_back(group); 
        } 
 
        return groups; 
    } 
 
    int findGroupOfState( 
        int state, 
        const vector<vector<int>>& groups 
    ) const 
    { 
        for (int i = 0; i < (int)groups.size(); i++) 
        { 
            for (int j = 0; j < (int)groups[i].size(); j++) 
            { 
                if (groups[i][j] == state) 
                { 
                    return i; 
                } 
            } 
        } 
 
        return -1; 
    } 
 
    vector<vector<int>> buildMinimizedTransitions( 
        const vector<vector<int>>& groups 
    ) const 
    { 
        vector<vector<int>> minimizedTransitions( 
            groups.size(), 
            vector<int>(numSymbols, -1) 
        ); 
 
        for (int i = 0; i < (int)groups.size(); i++) 
        { 
            int representativeState = groups[i][0]; 
 
            for (int symbol = 0; symbol < numSymbols; symbol++) 
            { 
                int destinationState = 
                    nextState[representativeState][symbol]; 
 
                int destinationGroup = 
                    findGroupOfState(destinationState, groups); 
 
                minimizedTransitions[i][symbol] = destinationGroup; 
            } 
        } 
 
        return minimizedTransitions; 
    } 
 
    vector<bool> buildMinimizedFinalStates( 
        const vector<vector<int>>& groups 
    ) const 
    { 
        vector<bool> minimizedFinalStates(groups.size(), false); 
 
        for (int i = 0; i < (int)groups.size(); i++) 
        { 
            for (int j = 0; j < (int)groups[i].size(); j++) 
            { 
                int state = groups[i][j]; 
 
                if (isFinal[state]) 
                { 
                    minimizedFinalStates[i] = true; 
                    break; 
                } 
            } 
        } 
 
        return minimizedFinalStates; 
    } 
 
    vector<bool> findDeadGroups( 
        const vector<vector<int>>& minimizedTransitions, 
        const vector<bool>& minimizedFinalStates, 
        int initialGroup 
    ) const 
    { 
        vector<bool> isDead(minimizedTransitions.size(), false); 
 
        for (int group = 0; group < (int)minimizedTransitions.size(); group++) 
        { 
            if (group == initialGroup) 
                continue; 
 
            if (minimizedFinalStates[group]) 
                continue; 
 
            bool staysInside = true; 
 
            for (int symbol = 0; symbol < numSymbols; symbol++) 
            { 
                if (minimizedTransitions[group][symbol] != group) 
                    staysInside = false; 
            } 
 
            isDead[group] = staysInside; 
        } 
 
        return isDead; 
    } 
 
    const vector<char>& getSymbols() const 
    { 
        return symbolOfIndex; 
    } 
 
    const vector<vector<bool>>& getEquivalentTable() const 
    { 
        return equivalent; 
    } 
}; 
 
int main()
{
    DFA dfa;

    dfa.readData();
    dfa.addDeadStateIfNeeded();

    if (!dfa.valid())
        return 1;

    dfa.initializeDistinguishabilityTable();

    dfa.printTable("Initial Distinguishability Table");

    dfa.propagateDistinguishability();

    dfa.printTable("Final Distinguishability Table");

    vector<pair<int, int>> equivalentPairs = dfa.findEquivalentPairs();
    cout << "Equivalent State Pairs:\n";

    if (equivalentPairs.empty())
        cout << "None\n";
    else
    {
        for (int i = 0; i < (int)equivalentPairs.size(); i++)
        {
            if (i > 0)
                cout << ", ";

            cout << "(" << equivalentPairs[i].first
                 << ", " << equivalentPairs[i].second << ")";
        }
        cout << "\n";
    }

    vector<vector<int>> groups = dfa.buildEquivalentGroups();

    vector<vector<int>> minimizedTransitions = dfa.buildMinimizedTransitions(groups);

    vector<bool> minimizedFinalStates = dfa.buildMinimizedFinalStates(groups);
    int initialGroup = dfa.findGroupOfState(0, groups);

    vector<bool> isDead = dfa.findDeadGroups(
        minimizedTransitions,
        minimizedFinalStates,
        initialGroup
    );

    cout << "\nEquivalence Classes:\n";

    for (int group = 0; group < (int)groups.size(); group++)
    {
        cout << "M" << group << " = {";

        for (int i = 0; i < (int)groups[group].size(); i++)
        {
            if (i > 0)
                cout << ", ";

            cout << groups[group][i];
        }

        cout << "}";

        if (isDead[group])
            cout << " (dead state)";

        cout << "\n";
    }

    cout << "\nMinimized DFA:\n";
    cout << "Initial State: M" << initialGroup << "\n";
    cout << "Final States:";

    bool hasFinalState = false;
    for (int group = 0; group < (int)minimizedFinalStates.size(); group++)
    {
        if (minimizedFinalStates[group])
        {
            cout << " M" << group;
            hasFinalState = true;
        }
    }

    if (!hasFinalState)
        cout << " None";

    cout << "\n\nState    ";
    const vector<char>& symbols = dfa.getSymbols();

    for (int symbol = 0; symbol < (int)symbols.size(); symbol++)
    {
        cout << symbols[symbol] << "    ";
    }

    cout << "\n";

    for (int group = 0; group < (int)groups.size(); group++)
    {
        if (isDead[group])
            continue;

        cout << "M" << group << "       ";

        for (int symbol = 0; symbol < (int)symbols.size(); symbol++)
        {
            int destination = minimizedTransitions[group][symbol];

            if (isDead[destination])
                cout << "-    ";
            else
                cout << "M" << destination << "   ";
        }

        cout << "\n";
    }

    return 0;
}
 
/* 
Test 1: Four-state a/b DFA (board input 1) 
4 8 
0 1 a 
0 2 b 
1 3 a 
1 1 b 
2 3 a 
2 2 b 
3 3 a 
3 3 b 
1 
3 
Expected groups: {0}, {1,2}, {3} 
Expected minimized DFA: 
State    a    b
M0       M1   M1
M1       M2   M1
M2       M2   M2

Test 2: Five-state a/b DFA (board input 2)
5 10 
0 2 a 
0 1 b 
1 3 a 
1 1 b 
2 3 a 
2 2 b 
3 3 a 
3 4 b 
4 4 a 
4 4 b 
1 
4 
Expected groups: {0}, {1,2}, {3}, {4} 
Expected minimized DFA: 
State    a    b
M0       M1   M1
M1       M2   M1
M2       M2   M3
M3       M3   M3

Test 3: Six-state a/b DFA (board input 3)
6 12 
0 1 a 
0 2 b 
1 4 a 
1 1 b 
2 4 a 
2 3 b 
3 4 a 
3 3 b 
4 4 a 
4 5 b 
5 5 a 
5 5 b 
2 
4 5 
Expected groups: {0}, {1,2,3}, {4,5} 
Expected minimized DFA: 
State    a    b
M0       M1   M1
M1       M2   M1
M2       M2   M2

Test 4: Letter/Digit DFA (board input 4) 
Board states 1-4 are mapped to 0-3. State 0 has no transition on D. 
4 7 
0 1 L 
1 2 L 
1 3 D 
2 2 L 
2 3 D 
3 2 L 
3 3 D 
3 
1 2 3
Expected groups: {0}, {1,2,3}, {4} (dead state added automatically) 
Expected minimized DFA: 
State    L    D
M0       M1   -
M1       M1   M1

Test 5: a/b DFA with dead state E (board input 5) 
Board states 1-3 are mapped to 0-2. States 1 and 2 have no transition on a. 
3 4 
0 1 a 
0 2 b 
1 2 b 
2 2 b 
3 
0 1 2 
Expected groups: {0}, {1,2}, {3} (dead state added automatically) 
Expected minimized DFA: 
State    a    b
M0       M1   M1
M1       -    M1
*/