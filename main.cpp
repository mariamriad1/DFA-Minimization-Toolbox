#include <bits/stdc++.h>
using namespace std;

class DFA
{
private:
    set<int> states;
    int initial;
    set<int> finalStates;
    set<char> alphabet;
    map<pair<int, char>, int> transition;
    map<pair<int, int>, bool> equivalent;

public:
    void readData()
    {
        int numStates, numTransitions;
        cin >> numStates >> numTransitions;

        for (int i = 0; i < numStates; i++)
            states.insert(i);

        initial = 0;

        for (int t = 0; t < numTransitions; t++)
        {
            int fromState, toState;
            char symbol;
            cin >> fromState >> toState >> symbol;

            alphabet.insert(symbol);
            transition[{fromState, symbol}] = toState;
        }

        int numFinal;
        cin >> numFinal;
        for (int i = 0; i < numFinal; i++)
        {
            int finalState;
            cin >> finalState;
            finalStates.insert(finalState);
        }
    }

    bool valid()
    {
        if (states.find(initial) == states.end())
        {
            cout << "Error: Initial state " << initial << " is not in the set of states\n";
            return false;
        }
        for (auto fs : finalStates)
        {
            if (states.find(fs) == states.end())
            {
                cerr << "Error: Final state '" << fs << "' is not in the set of states\n";
                return false;
            }
        }
        for (auto &entry : transition)
        {
            int toState = entry.second;
            if (states.find(toState) == states.end())
            {
                cerr << "Error: Transition leads to unknown state '" << toState << "'!\n";
                return false;
            }
        }

        for (int st : states)
            for (char symbol : alphabet)
                if (transition.count({st, symbol}) == 0)
                {
                    cerr << "Error: state " << st << " has no transition on '" << symbol << "'\n";
                    return false;
                }

        return true;
    }

    void deleteUnreachable()
    {
        queue<int> st;
        set<int> reachable;
        st.push(initial);
        reachable.insert(initial);
        while (!st.empty())
        {
            int curr = st.front();
            st.pop();
            for (auto alph : alphabet)
            {
                int stat = transition[{curr, alph}];
                if (states.find(stat) != states.end() &&
                    reachable.find(stat) == reachable.end())
                {
                    reachable.insert(stat);
                    st.push(stat);
                }
            }
        }
        for (auto s = states.begin(); s != states.end();)
        {
            if (reachable.find(*s) == reachable.end())
            {
                for (auto alph : alphabet)
                {
                    transition.erase({*s, alph});
                }
                s = states.erase(s);
            }
            else
            {
                ++s;
            }
        }
        for (auto s = finalStates.begin(); s != finalStates.end();)
        {
            if (reachable.find(*s) == reachable.end())
            {
                s = finalStates.erase(s);
            }
            else
            {
                ++s;
            }
        }
    }

    void initializeDistinguishabilityTable()
    {
        equivalent.clear();
        vector<int> stateVec(states.begin(), states.end());

        for (size_t i = 0; i < stateVec.size(); ++i)
        {
            for (size_t j = i + 1; j < stateVec.size(); ++j)
            {
                int p = stateVec[i];
                int q = stateVec[j];

                int u = min(p, q);
                int v = max(p, q);

                bool pIsFinal = (finalStates.count(p) > 0);
                bool qIsFinal = (finalStates.count(q) > 0);

                if (pIsFinal != qIsFinal)
                {
                    equivalent[{u, v}] = false;
                }
                else
                {
                    equivalent[{u, v}] = true;
                }
            }
        }
    }

    void printInitialTable()
    {
        vector<int> stateVec(states.begin(), states.end());
        cout << "\n--- Initial Distinguishability Table ---\n";

        for (size_t i = 1; i < stateVec.size(); ++i)
        {
            cout << "State " << stateVec[i] << " | ";
            for (size_t j = 0; j < i; ++j)
            {
                int u = min(stateVec[i], stateVec[j]);
                int v = max(stateVec[i], stateVec[j]);

                cout << (equivalent[{u, v}] ? " ✓ " : " X ") << " ";
            }
            cout << "\n";
        }

        cout << "        +";
        for (size_t j = 0; j < stateVec.size() - 1; ++j)
            cout << "---";
        cout << "\n          ";
        for (size_t j = 0; j < stateVec.size() - 1; ++j)
            cout << " " << stateVec[j] << " ";
        cout << "\n\n";
    }

    void propagateDistinguishability() {
        const int numStates = states.size();
        const int numSymbols = alphabet.size();

        vector<int> nameOfIndex(states.begin(), states.end());
        vector<char> symbolOfIndex(alphabet.begin(), alphabet.end());

        map<int, int> indexOfName;
        for (int state = 0; state < numStates; state++)
            indexOfName[nameOfIndex[state]] = state;

        vector<vector<int> > nextState(numStates, vector<int>(numSymbols));
        for (int state = 0; state < numStates; state++)
            for (int symbol = 0; symbol < numSymbols; symbol++)
                nextState[state][symbol] =
                        indexOfName.at(transition.at({nameOfIndex[state], symbolOfIndex[symbol]}));

        vector<vector<bool> > isEquivalent(numStates, vector<bool>(numStates, true));
        for (int first = 0; first < numStates; first++)
            for (int second = first + 1; second < numStates; second++)
                isEquivalent[first][second] =
                        equivalent.at({nameOfIndex[first], nameOfIndex[second]});

        vector<vector<vector<pair<int, int>>>> pairsThatLeadTo(
            numStates, vector<vector<pair<int, int> > >(numStates));

        for (int first = 0; first < numStates; first++)
            for (int second = first + 1; second < numStates; second++)
                for (int symbol = 0; symbol < numSymbols; symbol++) {
                    int targetOfFirst = nextState[first][symbol];
                    int targetOfSecond = nextState[second][symbol];

                    if (targetOfFirst == targetOfSecond)
                        continue;
                    if (targetOfFirst > targetOfSecond)
                        swap(targetOfFirst, targetOfSecond);

                    pairsThatLeadTo[targetOfFirst][targetOfSecond].push_back({first, second});
                }

        queue<pair<int, int> > newlyDistinguished;
        for (int first = 0; first < numStates; first++)
            for (int second = first + 1; second < numStates; second++)
                if (!isEquivalent[first][second])
                    newlyDistinguished.push({first, second});

        while (!newlyDistinguished.empty()) {
            auto [target1, target2] = newlyDistinguished.front();
            newlyDistinguished.pop();

            for (auto [first, second]: pairsThatLeadTo[target1][target2]) {
                if (!isEquivalent[first][second])
                    continue;

                isEquivalent[first][second] = false;
                newlyDistinguished.push({first, second});
            }
        }

        for (int first = 0; first < numStates; first++)
            for (int second = first + 1; second < numStates; second++)
                equivalent[{nameOfIndex[first], nameOfIndex[second]}] = isEquivalent[first][second];
    }

    map<pair<int, int>, bool>& getEquivalentTable()
    {
        return equivalent;
    }
};

int main()
{
    DFA dfa;
    return 0;
}
