#include <bits/stdc++.h>
#include<fstream>
using namespace std;
ofstream Myfile("sixcycles.txt");

struct pair_hash
{
    template <class T1, class T2>
    size_t operator()(const pair<T1, T2> &p) const
    {
        return hash<T1>()(p.first) * 31 + hash<T2>()(p.second);
    }
};

unordered_map<pair<int, int>, unordered_set<int>, pair_hash> Na_c, Nb_d;
unordered_map<pair<int, int>, unordered_set<int>, pair_hash> Pa_d, Qa_d;
unordered_map<pair<int, int>, unordered_set<pair<int, int>,pair_hash>, pair_hash> Ra_d;
unordered_map<int, unordered_set<int>> adj;  

void colorPartition( vector<int>& A, vector<int>& B, vector<int>& C, vector<int>& D) {
    srand(time(0)); 

    for (auto i: adj) {
        int color = rand() % 4; 
        if (color == 0) A.push_back(i.first);
        else if (color == 1) B.push_back(i.first);
        else if (color == 2) C.push_back(i.first);
        else D.push_back(i.first);
    }
}

void addEdge(int u, int v)
{
    adj[u].insert(v);
    adj[v].insert(u);
}

void insert_Na_c(int a, int c, int b)
{
    Na_c[{a, c}].insert(b);
    if (Na_c[{a, c}].size() == 2)
    {
        for (int d : adj[c])
        {
            Qa_d[{a, d}].insert(c);
        }
    }
}

void insert_Nb_d(int b, int d, int c)
{
    Nb_d[{b, d}].insert(c);
    if (Nb_d[{b, d}].size() == 2)
    {
        for (int a : adj[b])
        {
            Pa_d[{a, d}].insert(b);
        }
    }
}

void computeTables(vector<int> &A, vector<int> &B, vector<int> &C, vector<int> &D)
{

    Na_c.clear();
    Nb_d.clear();
    Pa_d.clear();
    Qa_d.clear();
    Ra_d.clear();

    for (int b : B)
    {
        for (int c : adj[b])
        {
            if (find(C.begin(), C.end(), c) != C.end())
            {
                for (int a : adj[b])
                {
                    if (find(A.begin(), A.end(), a) != A.end())
                    {
                        insert_Na_c(a, c, b);
                    }
                }
                for (int d : adj[c])
                {
                    if (find(D.begin(), D.end(), d) != D.end())
                    {
                        insert_Nb_d(b, d, c);
                    }
                }
            }
        }
    }

    for (int b : B)
    {
        for (int c : adj[b])
        {
            if (find(C.begin(), C.end(), c) != C.end())
            {
                unordered_set<int> Sa, Sd;
                for (int a : adj[b])
                {
                    if (find(A.begin(), A.end(), a) != A.end() &&
                        Na_c[{a, c}].size() == 1)
                    {
                        Sa.insert(a);
                    }
                }
                for (int d : adj[c])
                {
                    if (find(D.begin(), D.end(), d) != D.end() && Nb_d[{b, d}].size() == 1)
                    {
                        Sd.insert(d);
                    }
                }
                for (int a : Sa)
                {
                    for (int d : Sd)
                    {
                        Ra_d[{a, d}].insert({b, c});
                    }
                }
            }
        }
    }
}

void ReportCycle1(vector<int> &A, vector<int> &D)
{
    for (int a : A)
    {
        for (int d : D)
        {
            //report cycle 1
            if (Pa_d[{a, d}].size() >= 1 && Qa_d[{a, d}].size() >= 1)
            {
                for (int b1 : Pa_d[{a, d}])
                {
                    for (int c2 : Qa_d[{a, d}])
                    {
                        for (int c1 : Nb_d[{b1, d}])
                        {
                            for (int b2 : Na_c[{a, c2}])
                            {
                                if (b1 != b2 && c1 != c2)
                                {
                                    Myfile << a << " " << b1 << " " << c1 << " " << d << " " << c2 << " " << b2 << " " << a << endl;
                                }
                            }
                        }
                    }
                }
            }

            // report cycle 2
            if (Pa_d[{a, d}].size() >= 2)
            {
                for (auto it1 = Pa_d[{a, d}].begin(); it1 != Pa_d[{a, d}].end(); ++it1)
                {
                    for (auto it2 = next(it1); it2 != Pa_d[{a, d}].end(); ++it2)
                    {
                        int b1 = *it1, b2 = *it2;
                        for (int c1 : Nb_d[{b1, d}])
                        {
                            for (int c2 : Nb_d[{b2, d}])
                            {
                                if (c1 != c2)
                                {
                                    Myfile << a << " " << b1 << " " << c1 << " "
                                         << d << " " << c2 << "  " << b2 << " " << a << endl;
                                }
                            }
                        }
                    }
                }
            }
            // Report cycle 3
            if (Qa_d[{a, d}].size() >= 2)
            {
                for (auto it1 = Qa_d[{a, d}].begin(); it1 != Qa_d[{a, d}].end(); ++it1)
                {
                    for (auto it2 = next(it1); it2 != Qa_d[{a, d}].end(); ++it2)
                    {
                        int c1 = *it1, c2 = *it2;
                        for (int b1 : Na_c[{a,c1}])
                        {
                            for (int b2 : Na_c[{a, c2}])
                            {
                                if (b1 != b2)
                                {
                                    Myfile << a << " " << b1 << " " << c1 << " "
                                         << d << " " << c2 << "  " << b2 << " " << a << endl;
                                }
                            }
                        }
                    }
                }
            }

            // report cycle 4
            if (Ra_d[{a, d}].size() >= 2)
            {
                for (auto it1 = Ra_d[{a, d}].begin(); it1 != Ra_d[{a, d}].end(); ++it1)
                {
                    for (auto it2 = next(it1); it2 != Ra_d[{a, d}].end(); ++it2)
                    {
                        pair<int, int> p1 = *it1, p2 = *it2;
                        if (p1 != p2)
                        {
                            Myfile << a << " " << p1.first << " " << p1.second << " "
                                 << d << " " << p2.second << " " << p2.first << " " << a << endl;
                        }
                    }
                }
            }

            // report cycle 5
            if (!Pa_d[{a, d}].empty() && Ra_d[{a, d}].size() >= 1)
            {
                for (int b : Pa_d[{a, d}])
                {
                    for (auto it : Ra_d[{a, d}])
                    {
                        if (b != it.first)
                        {
                            Myfile  << a << " " << b << " "
                                 << d << " " << it.second << " " << it.first << " " << a << endl;
                        }
                    }
                }
            }

            // report cycle 6
            if (!Qa_d[{a, d}].empty() && Ra_d[{a, d}].size() >= 1)
            {
                for (int c : Qa_d[{a, d}])
                {
                    for (auto it : Ra_d[{a, d}])
                    {
                        if (c != it.first)
                        {
                            
                            Myfile<< a << " " << c << " "
                                 << d << " " << it.second << " " << it.first << " " << a << endl;
                        }
                    }
                }
            }
        }
    }
}

int main()
{
    cout<<"start entering the edges"<<endl;
    while(true){
        int u, v;
        cin >> u >> v;
        if(u == -1){
            cout<<"break"<<endl;
            break;
        } 
        addEdge( u, v);
    }

    vector<int> A;
    vector<int> B;
    vector<int> C;
    vector<int> D;
    
    colorPartition(A,B,C,D);
    computeTables(A,B,C,D);
    ReportCycle1(A,D);
    cout<<"Work Finished";
}

