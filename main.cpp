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

            for (auto [first, second] : pairsThatLeadTo[target1][target2])
            {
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
        for (int i = 0; i < groups.size(); i++)
        {
            for (int j = 0; j < groups[i].size(); j++)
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

        for (int i = 0; i < groups.size(); i++)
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

        for (int i = 0; i < groups.size(); i++)
        {
            for (int j = 0; j < groups[i].size(); j++)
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

    if (!dfa.valid())
        return 1;

    dfa.initializeDistinguishabilityTable();

    dfa.printTable("Initial Distinguishability Table");

    dfa.propagateDistinguishability();

    dfa.printTable("Final Distinguishability Table");

    return 0;
}
