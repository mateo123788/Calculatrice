// Calculatrice console avec cadre ASCII - C++17
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include <limits>

using namespace std;

struct State {
    double last = 0.0;
    double mem  = 0.0;
    vector<string> history;
    bool running = true;
};

// Couleurs ANSI
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE   = "\033[34m";
const string MAGENTA= "\033[35m";
const string CYAN   = "\033[36m";
const string RESET  = "\033[0m";

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\x1b[2J\x1b[H";
#endif
}

string formatDouble(double x) {
    stringstream ss;
    ss << fixed << setprecision(6) << x;
    string s = ss.str();
    while (s.size() > 1 && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s;
}

void addHistory(State& st, const string& line) {
    st.history.push_back(line);
    if (st.history.size() > 8) st.history.erase(st.history.begin());
}

void renderHUD(const State& st) {
    cout << BLUE << "+----------------------------------------+" << RESET << endl;
    cout << BLUE << "|          " << MAGENTA << "CALCULATRICE TERMINAL" << BLUE << "         |" << RESET << endl;
    cout << BLUE << "+----------------------------------------+" << RESET << endl;
    cout << "| Dernier resultat: " << setw(25) << GREEN << formatDouble(st.last) << RESET << " |\n";
    cout << "| Memoire:          " << setw(25) << YELLOW << formatDouble(st.mem) << RESET << " |\n";
    cout << BLUE << "+----------------------------------------+" << RESET << endl;

    cout << "| Historique:                            |\n";
    if (st.history.empty()) {
        cout << "| (vide)                                 |\n";
    } else {
        for (const auto& h : st.history) {
            cout << "| " << h;
            int pad = 40 - h.length();
            for (int i = 0; i < pad; ++i) cout << ' ';
            cout << "|\n";
        }
    }

    cout << BLUE << "+----------------------------------------+" << RESET << endl;
    cout << "| " << CYAN << "[1]+ [2]- [3]* [4]/ [5]^ [6]sqrt [7]%" << RESET << "       |\n";
    cout << "| " << CYAN << "[8]1/x [9]±" << RESET << "                          |\n";
    cout << "| " << CYAN << "[M]MR [N]MC [A]M+ [S]M- [C]Effacer [Q]Quitter" << RESET << " |\n";
    cout << BLUE << "+----------------------------------------+" << RESET << endl;
    cout << "Choix: ";
}

double askNumber(const string& label, double defaultVal = 0.0, bool showDefault = false) {
    while (true) {
        cout << label;
        if (showDefault) cout << " (" << formatDouble(defaultVal) << ")";
        cout << ": ";
        double x;
        if (cin >> x) {
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Entree invalide. Reessaie.\n";
    }
}

int main() {
    State st;
    cout.setf(std::ios::fixed);
    cout << setprecision(6);

    while (st.running) {
        clearScreen();
        renderHUD(st);

        string choice;
        if (!std::getline(cin, choice) || choice.empty()) continue;
        char c = std::toupper(static_cast<unsigned char>(choice[0]));
        clearScreen();

        switch (c) {
            case '1': {
                double a = askNumber("Premier nombre", st.last, true);
                double b = askNumber("Deuxième nombre", 0.0);
                st.last = a + b;
                addHistory(st, formatDouble(a) + " + " + formatDouble(b) + " = " + formatDouble(st.last));
                break;
            }
            case '2': {
                double a = askNumber("Premier nombre", st.last, true);
                double b = askNumber("Deuxième nombre", 0.0);
                st.last = a - b;
                addHistory(st, formatDouble(a) + " - " + formatDouble(b) + " = " + formatDouble(st.last));
                break;
            }
            case '3': {
                double a = askNumber("Premier nombre", st.last, true);
                double b = askNumber("Deuxième nombre", 0.0);
                st.last = a * b;
                addHistory(st, formatDouble(a) + " * " + formatDouble(b) + " = " + formatDouble(st.last));
                break;
            }
            case '4': {
                double a = askNumber("Numerateur", st.last, true);
                double b = askNumber("Denominateur", 1.0);
                if (b == 0.0) {
                    cout << "Erreur: division par zero.\n";
                    addHistory(st, formatDouble(a) + " / " + formatDouble(b) + " = Erreur");
                } else {
                    st.last = a / b;
                    addHistory(st, formatDouble(a) + " / " + formatDouble(b) + " = " + formatDouble(st.last));
                }
                break;
            }
            case '5': {
                double a = askNumber("Base", st.last, true);
                double b = askNumber("Exposant", 2.0);
                st.last = std::pow(a, b);
                addHistory(st, formatDouble(a) + "^" + formatDouble(b) + " = " + formatDouble(st.last));
                break;
            }
            case '6': {
                double a = askNumber("x", st.last, true);
                if (a < 0.0) {
                    cout << "Erreur: racine d'un nombre negatif.\n";
                    addHistory(st, "sqrt(" + formatDouble(a) + ") = Erreur");
                } else {
                    st.last = std::sqrt(a);
                    addHistory(st, "sqrt(" + formatDouble(a) + ") = " + formatDouble(st.last));
                }
                break;
            }
            case '7': {
                double a = askNumber("Pourcentage (%)", 10.0);
                double b = askNumber("De (valeur de base)", st.last, true);
                st.last = (a * b) / 100.0;
                addHistory(st, formatDouble(a) + "% de " + formatDouble(b) + " = " + formatDouble(st.last));
                break;
            }
            case '8': {
                double a = askNumber("x", st.last, true);
                if (a == 0.0) {
                    cout << "Erreur: 1/0.\n";
                    addHistory(st, "1/" + formatDouble(a) + " = Erreur");
                } else {
                    st.last = 1.0 / a;
                    addHistory(st, "1/" + formatDouble(a) + " = " + formatDouble(st.last));
                }
                break;
            }
            case '9': {
                double a = askNumber("x", st.last, true);
                st.last = -a;
                addHistory(st, "±(" + formatDouble(a) + ") = " + formatDouble(st.last));
                break;
            }

            // Memoire
            case 'M': st.last = st.mem; addHistory(st, "MR → " + formatDouble(st.mem)); break;
            case 'N': st.mem = 0.0; addHistory(st, "MC (memoire effacee)"); break;
            case 'A': { double x = askNumber("Ajouter à M", st.last, true); st.mem += x; addHistory(st, "M+ " + formatDouble(x) + " → M=" + formatDouble(st.mem)); break; }
            case 'S': { double x = askNumber("Soustraire de M", st.last, true); st.mem -= x; addHistory(st, "M- " + formatDouble(x) + " → M=" + formatDouble(st.mem)); break; }

            case 'C': st.history.clear(); addHistory(st, "(Historique efface)"); break;
            case 'Q': st.running = false; break;
            default: cout << "Choix inconnu.\n"; break;
        }
    }

    clearScreen();
    cout << "+----------------------------------------+\n";
    cout << "| Gawdamn mister freeze !|\n";
    cout << "+----------------------------------------+\n";
    return 0;
}
