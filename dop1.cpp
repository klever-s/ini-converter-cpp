#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace std;

int main() {
    system("chcp 65001 > nul");
    ifstream fin("schedule.ini");
    int n = 0, nomer = 0, i, j, k;
    bool chislo;
    string A, Z, sekciya = "", sek[1000], kluch[1000], znach[1000];
    while (getline(fin, A)) {
        nomer++;
        while (A != "" && A[0] == ' ') A.erase(0, 1);
        while (A != "" && A.back() == ' ') A.pop_back();
        if (A != "" && A[0] == '[') {
            if (A.back() != ']') {
                cout << "Ошибка в строке " << nomer << endl;
                return 0;
            }
            sekciya = A.substr(1, A.length() - 2);
        } else if (A != "" && A[0] != ';' && A[0] != '#') {
            k = -1;
            for (i = 0; i < A.length(); i++)
                if (A[i] == '=' && k == -1) k = i;
            if (k < 1) {
                cout << "Ошибка в строке " << nomer << endl;
                return 0;
            }
            sek[n] = sekciya;
            kluch[n] = A.substr(0, k);
            znach[n] = A.substr(k + 1);
            while (kluch[n].back() == ' ') kluch[n].pop_back();
            while (znach[n] != "" && znach[n][0] == ' ') znach[n].erase(0, 1);
            n++;
        }
    }
    ofstream fout("schedule.ron");
    fout << "(" << endl;
    for (i = 0; i < n; i++) {
        if (i == 0 || sek[i] != sek[i - 1]) {
            if (i > 0) fout << "    )," << endl;
            fout << "    " << sek[i] << ": (" << endl;
        }
        chislo = (znach[i] != "");
        for (j = 0; j < znach[i].length(); j++)
            if (znach[i][j] < '0' || znach[i][j] > '9') chislo = false;
        if (chislo) fout << "        " << kluch[i] << ": " << znach[i] << "," << endl;
        else {
            Z = "";
            for (j = 0; j < znach[i].length(); j++) {
                if (znach[i][j] == '"' || znach[i][j] == '\\') Z = Z + '\\';
                Z = Z + znach[i][j];
            }
            fout << "        " << kluch[i] << ": " << '"' << Z << '"' << "," << endl;
        }
    }
    if (n > 0) fout << "    )," << endl;
    fout << ")" << endl;
    return 0;
}
