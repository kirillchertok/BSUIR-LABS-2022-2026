#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
void Normalization(vector<int>&);
void Zero(vector<int>&, int);
vector<int> AddNum(const vector<int>&, const vector<int>&, int);
int GetBit(const vector<int>&, int);
vector<int> Multipltiplication(const vector<int>&, int, int);
void GenerateSequence(vector<int>, const vector<vector<int>>&, int, int, vector<pair<int, vector<int>> >&);
int main() 
{
    int num;
    cin >> num;
    if (num == 1) 
    {
        cout << "1";
        return 0;
    }
    num--;
    vector<pair<int, vector<int>>> sequence;
    int k = 1;
    while (num / 2 >= sequence.size())
    {
        vector<int> a(k + 1);
        a[k] = 1;
        vector<vector<int>> b(k + 1);
        b[0].push_back(1);
        Zero(b[0], k + 1);
        for (int i = 0; i < k; ++i) {
            b[i + 1] = Multipltiplication(b[i], 10, k + 1);
        }
        GenerateSequence(a, b, k, 0, sequence);
        k++;
    }
    /*for (int k = 1; num / 2 >= sequence.size(); ++k)
    {
        vector<int> a(k + 1);
        a[k] = 1;
        vector<vector<int>> b(k + 1);
        b[0].push_back(1);
        Zero(b[0], k + 1);
        for (int i = 0; i < k; ++i) {
            b[i + 1] = Multipltiplication(b[i], 10, k + 1);
        }
        GenerateSequence(a, b, k, 0, sequence);
    }*/
    for (int i = 0; i < sequence.size(); i++)
    {
        reverse(sequence[i].second.begin(), sequence[i].second.end());
    }
    sort(sequence.begin(), sequence.end());
    num--;
    vector<int> answer = sequence[num / 2].second;
    reverse(answer.begin(), answer.end());
    if (num % 2) 
    {
        answer[0] ^= 1;
    }
    for (int k = sequence[num / 2].first; k >= 0; k--) 
    {
        cout << GetBit(answer, k);
    }
    return 0;
}
vector<int> AddNum(const vector<int>& a, const vector<int>& b, int k)
{
    vector<int> c(max(a.size(), b.size()) + 1);
    for (int i = 0; i < c.size(); i++)
    {
        if (i < a.size()) {
            c[i] += a[i];
        }
        if (i < b.size()) {
            c[i] += b[i];
        }
    }
    Normalization(c);
    Zero(c, k);
    return c;
}
void Normalization(vector<int>& c) 
{
    for (int i = 0; i < c.size() - 1; i++) 
    {
        c[i + 1] += c[i] >> 1;
        c[i] &= 1;
    }
}
void Zero(vector<int>& c, int x) 
{
    c.resize(x + 1);
    c[x] = 0;
}
void GenerateSequence(vector<int> n, const vector<vector<int>>& p, int k, int i, vector<pair<int, vector<int>> >& v) 
{
    if (i == k) {
        n.resize(k + 1);
        if (GetBit(n, k)) {
            v.push_back(make_pair(k, n));
        }
        return;
    }
    if (GetBit(n, i)) {
        return;
    }
    GenerateSequence(n, p, k, i + 1, v);
    if (i) {
        GenerateSequence(AddNum(n, p[i], k + 1), p, k, i + 1, v);
    }
    return;
}
int GetBit(const vector<int>& v, int b)
{
    return v[b] & 1;
}
vector<int> Multipltiplication(const vector<int>& a, int x, int k)
{
    vector<int> b = a;
    b.push_back(0);
    for (int i = 0; i < b.size(); i++) {
        b[i] *= x;
    }
    Normalization(b);
    Zero(b, k);

    return b;
}