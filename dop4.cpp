#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    ostream cnull(nullptr);

    system("chcp 65001 > nul");
    int n, nomer, i, j, k, rezhim, povtor;
    bool chislo;
    string A, Z, sekciya, sek[1000], kluch[1000], znach[1000];
    clock_t nachalo;
    double vremya;
    for (rezhim = 0; rezhim < 3; rezhim++) {
        nachalo = clock();
        for (povtor = 0; povtor < 100; povtor++) {
            ifstream fin("schedule.ini");
            n = 0;
            nomer = 0;
            sekciya = "";
            while (getline(fin, A)) {
                nomer++;
                while (A != "" && A[0] == ' ') A.erase(0, 1);
                while (A != "" && A.back() == ' ') A.pop_back();
                if (A != "" && A[0] == '[') {
                    if (A.back() != ']') {
                        cnull << "Ошибка в строке " << nomer << endl;
                        return 0;
                    }
                    sekciya = A.substr(1, A.length() - 2);
                } else if (A != "" && A[0] != ';' && A[0] != '#') {
                    k = -1;
                    for (i = 0; i < A.length(); i++)
                        if (A[i] == '=' && k == -1) k = i;
                    if (k < 1) {
                        cnull << "Ошибка в строке " << nomer << endl;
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
            fin.close();
            if (rezhim == 1) {
                cnull << "(" << endl;
                for (i = 0; i < n; i++) {
                    if (i == 0 || sek[i] != sek[i - 1]) {
                        if (i > 0) cnull << "    )," << endl;
                        cnull << "    " << sek[i] << ": (" << endl;
                    }
                    chislo = (znach[i] != "");
                    for (j = 0; j < znach[i].length(); j++)
                        if (znach[i][j] < '0' || znach[i][j] > '9') chislo = false;
                    if (chislo) cnull << "        " << kluch[i] << ": " << znach[i] << "," << endl;
                    else {
                        Z = "";
                        for (j = 0; j < znach[i].length(); j++) {
                            if (znach[i][j] == '"' || znach[i][j] == '\\') Z = Z + '\\';
                            Z = Z + znach[i][j];
                        }
                        cnull << "        " << kluch[i] << ": " << '"' << Z << '"' << "," << endl;
                    }
                }
                if (n > 0) cnull << "    )," << endl;
                cnull << ")" << endl;
            }
            if (rezhim == 2) {
                cnull << "<?xml version='1.0' encoding='UTF-8'?>" << endl;
                cnull << "<schedule>" << endl;
                for (i = 0; i < n; i++) {
                    if (i == 0 || sek[i] != sek[i - 1]) {
                        if (i > 0) cnull << "    </" << sek[i - 1] << ">" << endl;
                        cnull << "    <" << sek[i] << ">" << endl;
                    }
                    Z = "";
                    for (j = 0; j < znach[i].length(); j++) {
                        if (znach[i][j] == '&') Z = Z + "&amp;";
                        else if (znach[i][j] == '<') Z = Z + "&lt;";
                        else if (znach[i][j] == '>') Z = Z + "&gt;";
                        else Z = Z + znach[i][j];
                    }
                    cnull << "        <" << kluch[i] << ">" << Z << "</" << kluch[i] << ">" << endl;
                }
                if (n > 0) cnull << "    </" << sek[n - 1] << ">" << endl;
                cnull << "</schedule>" << endl;
            }
        }
        vremya = (double) (clock() - nachalo) * 1000 / CLOCKS_PER_SEC;
        if (rezhim == 0) cout << "INI -> объект: " << vremya << " мс" << endl;
        if (rezhim == 1) cout << "INI -> RON: " << vremya << " мс" << endl;
        if (rezhim == 2) cout << "INI -> XML: " << vremya << " мс" << endl;
    }
    return 0;
}
