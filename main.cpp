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
    map<pair<int, int>, bool> marked;

public:
    void readDate()
    {
        cin >> initial;
        int szStates, szFinal, szAlpha;
        cin >> szStates >> szAlpha >> szFinal;
        for (int i = 0; i < szStates; i++)
        {
            int x;
            cin >> x;
            states.insert(x);
        }

        for (int i = 0; i < szAlpha; i++)
        {
            char x;
            cin >> x;
            alphabet.insert(x);
        }
        for (int i = 0; i < szFinal; i++)
        {
            int x;
            cin >> x;
            finalStates.insert(x);
        }

        for (auto st : states)
        {
            for (char alph : alphabet)
            {
                cout << "State" << st << " and alphabet " << alph << "  next state -> ";
                int x;
                cin >> x;
                transition[{st, alph}] = x;
            }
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
        marked.clear();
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
                    marked[{u, v}] = true;
                }
                else
                {
                    marked[{u, v}] = false;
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

                cout << (marked[{u, v}] ? " X " : " - ") << " ";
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

    map<pair<int, int>, bool>& getMarkedTable()
    {
        return marked;
    }
};

int main()
{
    DFA dfa;
    return 0;
}
