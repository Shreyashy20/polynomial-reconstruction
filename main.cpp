#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <regex>
#include <cctype>
#include <cmath>
using namespace std;

long long convertToDecimal(const string &value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = 10 + (tolower(c) - 'a');
        result = result * base + digit;
    }
    return result;
}

vector<double> solveSystem(vector<vector<double>> A, vector<double> B) {
    int n = A.size();
    for (int i = 0; i < n; i++) {
        double pivot = A[i][i];
        for (int j = 0; j < n; j++) A[i][j] /= pivot;
        B[i] /= pivot;
        for (int k = 0; k < n; k++) {
            if (k == i) continue;
            double factor = A[k][i];
            for (int j = 0; j < n; j++) A[k][j] -= factor * A[i][j];
            B[k] -= factor * B[i];
        }
    }
    return B;
}

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;
    ifstream fin(argv[1]);
    if (!fin) return 1;
    stringstream buffer;
    buffer << fin.rdbuf();
    string json = buffer.str();

    int n, k;
    map<int, pair<int, string>> roots;
    size_t posN = json.find("\"n\"");
    size_t posK = json.find("\"k\"");
    n = stoi(json.substr(json.find(":", posN) + 1));
    k = stoi(json.substr(json.find(":", posK) + 1));

    regex re("\"(\\d+)\": \\{[^}]*\"base\": \"(\\d+)\",[^}]*\"value\": \"([^\"]+)\"");
    smatch match;
    string::const_iterator searchStart(json.cbegin());
    while (regex_search(searchStart, json.cend(), match, re)) {
        int x = stoi(match[1]);
        int base = stoi(match[2]);
        string value = match[3];
        roots[x] = {base, value};
        searchStart = match.suffix().first;
    }

    vector<pair<int, long long>> points;
    for (auto &kv : roots) {
        int x = kv.first;
        int base = kv.second.first;
        string val = kv.second.second;
        long long y = convertToDecimal(val, base);
        points.push_back({x, y});
    }

    vector<vector<double>> A(k, vector<double>(k, 0));
    vector<double> B(k, 0);
    for (int i = 0; i < k; i++) {
        int x = points[i].first;
        long long y = points[i].second;
        B[i] = y;
        double xp = 1;
        for (int j = 0; j < k; j++) {
            A[i][j] = xp;
            xp *= x;
        }
    }

    vector<double> coeffs = solveSystem(A, B);

    for (int i = 0; i < k; i++) cout << round(coeffs[i]) << " ";
    cout << endl;

    for (auto &p : points) {
        int x = p.first;
        long long expected = p.second;
        double val = 0, xp = 1;
        for (int i = 0; i < k; i++) {
            val += coeffs[i] * xp;
            xp *= x;
        }
        cout << round(val) << " ";
    }
    cout << endl;
}
