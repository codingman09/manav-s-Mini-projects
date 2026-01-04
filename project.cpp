#include <iostream>
#include <stack>
#include <queue>
#include <string>
#include <algorithm>
#include <cctype>
#include <cmath>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// ========================== COLOR UTILITY ==========================
void setColor(int color) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#endif
}

// ========================== EXPRESSION MODULE ==========================

// Function to check operator precedence
int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return -1;
}

// Balanced Parentheses Checker
bool isBalanced(const string &expr) {
    stack<char> s;
    for (char ch : expr) {
        if (ch == '(' || ch == '{' || ch == '[')
            s.push(ch);
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.empty()) return false;
            char top = s.top(); s.pop();
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '['))
                return false;
        }
    }
    return s.empty();
}

bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

// Infix → Postfix (Handles multi-digit)
string infixToPostfix(const string &s) {
    stack<char> st;
    string result = "";

    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (isdigit(c)) {
            string num = "";
            while (i < s.length() && isdigit(s[i])) num += s[i++];
            i--;
            result += num + " ";
        }
        else if (isalpha(c)) {
            result += c; result += " ";
        }
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top(); result += " "; st.pop();
            }
            if (!st.empty()) st.pop();
        }
        else if (isOperator(c)) {
            while (!st.empty() && precedence(c) <= precedence(st.top())) {
                result += st.top(); result += " "; st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        result += st.top(); result += " "; st.pop();
    }
    return result;
}

// Infix → Prefix
string infixToPrefix(string infix) {
    reverse(infix.begin(), infix.end());
    for (char &c : infix) {
        if (c == '(') c = ')';
        else if (c == ')') c = '(';
    }
    string postfix = infixToPostfix(infix);
    reverse(postfix.begin(), postfix.end());
    return postfix;
}

// Postfix → Prefix
string postfixToPrefix(string postfix) {
    stack<string> s;
    for (size_t i = 0; i < postfix.length(); i++) {
        if (isdigit(postfix[i])) {
            string num = "";
            while (i < postfix.length() && isdigit(postfix[i])) num += postfix[i++];
            i--;
            s.push(num);
        }
        else if (isalpha(postfix[i])) {
            string op(1, postfix[i]);
            s.push(op);
        }
        else if (isOperator(postfix[i])) {
            if (s.size() < 2) continue;
            string op1 = s.top(); s.pop();
            string op2 = s.top(); s.pop();
            string temp = string(1, postfix[i]) + " " + op2 + " " + op1;
            s.push(temp);
        }
    }
    return s.empty() ? "" : s.top();
}

// ========== POSTFIX & PREFIX EVALUATION MODULE ==========

// Evaluate Postfix Expression
double evaluatePostfix(const string &expr) {
    stack<double> st;
    string token = "";
    for (size_t i = 0; i < expr.length(); i++) {
        char c = expr[i];
        if (isdigit(c)) {
            string num = "";
            while (i < expr.length() && (isdigit(expr[i]) || expr[i] == '.'))
                num += expr[i++];
            i--;
            st.push(stod(num));
        }
        else if (isOperator(c)) {
            if (st.size() < 2) continue;
            double val1 = st.top(); st.pop();
            double val2 = st.top(); st.pop();
            switch (c) {
                case '+': st.push(val2 + val1); break;
                case '-': st.push(val2 - val1); break;
                case '*': st.push(val2 * val1); break;
                case '/': st.push(val2 / val1); break;
                case '^': st.push(pow(val2, val1)); break;
            }
        }
    }
    return st.empty() ? 0 : st.top();
}

// Evaluate Prefix Expression
double evaluatePrefix(const string &expr) {
    stack<double> st;
    for (int i = expr.length() - 1; i >= 0; i--) {
        char c = expr[i];
        if (isdigit(c)) {
            string num = "";
            while (i >= 0 && (isdigit(expr[i]) || expr[i] == '.'))
                num = expr[i--] + num;
            i++;
            st.push(stod(num));
        }
        else if (isOperator(c)) {
            if (st.size() < 2) continue;
            double val1 = st.top(); st.pop();
            double val2 = st.top(); st.pop();
            switch (c) {
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
                case '^': st.push(pow(val1, val2)); break;
            }
        }
    }
    return st.empty() ? 0 : st.top();
}

// Expression Menu
void expressionMenu() {
    int choice;
    string expr;

    while (true) {
        setColor(11);
        cout << "\n========== EXPRESSION CONVERSION TOOL ==========\n";
        setColor(7);
        cout << "1️⃣  Check Balanced Parentheses\n";
        cout << "2️⃣  Convert Infix → Postfix\n";
        cout << "3️⃣  Convert Infix → Prefix\n";
        cout << "4️⃣  Convert Postfix → Prefix\n";
        cout << "5️⃣  Evaluate Postfix Expression\n";
        cout << "6️⃣  Evaluate Prefix Expression\n";
        cout << "7️⃣  Return to Main Menu\n";
        cout << "----------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter Expression: ";
                getline(cin, expr);
                if (isBalanced(expr)) { setColor(10); cout << "✅ Balanced!\n"; }
                else { setColor(12); cout << "❌ Not Balanced!\n"; }
                setColor(7);
                break;

            case 2:
                cout << "Enter Infix Expression: ";
                getline(cin, expr);
                {
                    string postfix = infixToPostfix(expr);
                    cout << "👉 Postfix: ";
                    setColor(14); cout << postfix << endl; setColor(7);
                    cout << "🔹 Do you want to evaluate it (y/n)? ";
                    char evalChoice; cin >> evalChoice;
                    if (evalChoice == 'y' || evalChoice == 'Y') {
                        cout << "👉 Result = ";
                        setColor(10); cout << evaluatePostfix(postfix) << endl; setColor(7);
                    }
                }
                break;

            case 3:
                cout << "Enter Infix Expression: ";
                getline(cin, expr);
                {
                    string prefix = infixToPrefix(expr);
                    cout << "👉 Prefix: ";
                    setColor(14); cout << prefix << endl; setColor(7);
                    cout << "🔹 Do you want to evaluate it (y/n)? ";
                    char evalChoice; cin >> evalChoice;
                    if (evalChoice == 'y' || evalChoice == 'Y') {
                        cout << "👉 Result = ";
                        setColor(10); cout << evaluatePrefix(prefix) << endl; setColor(7);
                    }
                }
                break;

            case 4:
                cout << "Enter Postfix Expression: ";
                getline(cin, expr);
                cout << "👉 Prefix: ";
                setColor(14); cout << postfixToPrefix(expr) << endl; setColor(7);
                break;

            case 5:
                cout << "Enter Postfix Expression: ";
                getline(cin, expr);
                cout << "👉 Result = ";
                setColor(10); cout << evaluatePostfix(expr) << endl; setColor(7);
                break;

            case 6:
                cout << "Enter Prefix Expression: ";
                getline(cin, expr);
                cout << "👉 Result = ";
                setColor(10); cout << evaluatePrefix(expr) << endl; setColor(7);
                break;

            case 7:
                return;

            default:
                cout << "Invalid Choice!\n";
        }
    }
}

// ========================== HOSPITAL MANAGEMENT SYSTEM ==========================

struct Patient {
    string name;
    int age;
    int condition; // 1=Critical, 2=Serious, 3=Medium, 4=Low
};

struct CompareCondition {
    bool operator()(Patient const &a, Patient const &b) {
        return a.condition > b.condition; // Lower number = higher priority
    }
};

void hospitalMenu() {
    priority_queue<Patient, vector<Patient>, CompareCondition> pq;
    vector<Patient> treated;
    int choice;

    while (true) {
        setColor(11);
        cout << "\n========== HOSPITAL PATIENT MANAGEMENT ==========\n";
        setColor(7);
        cout << "1️⃣  Add New Patient\n";
        cout << "2️⃣  Serve Next Patient\n";
        cout << "3️⃣  Show Waiting Patients\n";
        cout << "4️⃣  Show Treated Patients\n";
        cout << "5️⃣  Return to Main Menu\n";
        cout << "----------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                Patient p;
                cout << "Enter Patient Name: ";
                getline(cin, p.name);
                cout << "Enter Age: ";
                cin >> p.age;

                cout << "\nSelect Patient Condition:\n";
                setColor(12); cout << "1. Critical / Emergency (Red)\n";
                setColor(14); cout << "2. Serious Priority (Yellow)\n";
                setColor(9);  cout << "3. Medium Priority (Blue)\n";
                setColor(10); cout << "4. Low Priority (Green)\n";
                setColor(7);
                cout << "Enter choice (1–4): ";
                cin >> p.condition;

                if (p.condition < 1 || p.condition > 4) {
                    setColor(12);
                    cout << "❌ Invalid condition selected!\n";
                    setColor(7);
                    break;
                }

                pq.push(p);
                setColor(10);
                cout << "✅ Patient Added Successfully!\n";
                setColor(7);
                break;
            }

            case 2:
                if (pq.empty()) {
                    setColor(12);
                    cout << "❌ No Patients in Queue!\n";
                    setColor(7);
                } else {
                    Patient p = pq.top(); pq.pop();
                    setColor(14);
                    cout << "\n🚑 Serving Patient: " << p.name
                         << " (Age: " << p.age << ")\n";

                    string condColor;
                    switch (p.condition) {
                        case 1: condColor = "Critical / Emergency (Red)"; break;
                        case 2: condColor = "Serious Priority (Yellow)"; break;
                        case 3: condColor = "Medium Priority (Blue)"; break;
                        case 4: condColor = "Low Priority (Green)"; break;
                    }

                    cout << "🩺 Condition: " << condColor << endl;
                    setColor(10);
                    cout << "✅ Patient Treated Successfully!\n";
                    treated.push_back(p);
                    setColor(7);
                }
                break;

            case 3: {
                if (pq.empty()) {
                    setColor(12);
                    cout << "❌ No Patients Waiting!\n";
                    setColor(7);
                } else {
                    setColor(14);
                    cout << "\n🧾 Current Waiting List:\n";
                    priority_queue<Patient, vector<Patient>, CompareCondition> temp = pq;
                    while (!temp.empty()) {
                        Patient p = temp.top(); temp.pop();
                        string condColor;
                        switch (p.condition) {
                            case 1: condColor = "Critical / Emergency (Red)"; break;
                            case 2: condColor = "Serious Priority (Yellow)"; break;
                            case 3: condColor = "Medium Priority (Blue)"; break;
                            case 4: condColor = "Low Priority (Green)"; break;
                        }
                        cout << "👤 " << p.name << " (Age: " << p.age 
                             << ", Condition: " << condColor << ")\n";
                    }
                    setColor(7);
                }
                break;
            }

            case 4: {
                if (treated.empty()) {
                    setColor(12);
                    cout << "❌ No Patients Treated Yet!\n";
                    setColor(7);
                } else {
                    setColor(14);
                    cout << "\n🩺 Treated Patients List:\n";
                    for (size_t i = 0; i < treated.size(); i++) {
                        string condColor;
                        switch (treated[i].condition) {
                            case 1: condColor = "Critical / Emergency (Red)"; break;
                            case 2: condColor = "Serious Priority (Yellow)"; break;
                            case 3: condColor = "Medium Priority (Blue)"; break;
                            case 4: condColor = "Low Priority (Green)"; break;
                        }
                        cout << i + 1 << ". " << treated[i].name
                             << " (Age: " << treated[i].age
                             << ", Condition: " << condColor << ")\n";
                    }
                    setColor(7);
                }
                break;
            }

            case 5:
                return;

            default:
                cout << "Invalid choice!\n";
        }
    }
}

// ========================== MAIN MENU ==========================

int main() {
    int mainChoice;

    while (true) {
        setColor(11);
        cout << "\n==============================================\n";
        cout << "   💡 DUAL FUNCTION PROJECT: STACK + PRIORITY QUEUE\n";
        cout << "==============================================\n";
        setColor(7);
        cout << "1️⃣  Expression Conversion & Parenthesis Checker\n";
        cout << "2️⃣  Hospital Patient Management System\n";
        cout << "3️⃣  Exit\n";
        cout << "----------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> mainChoice;
        cin.ignore();

        switch (mainChoice) {
            case 1: expressionMenu(); break;
            case 2: hospitalMenu(); break;
            case 3:
                setColor(10);
                cout << "\n👋 Exiting... Thank you for using the system!\n";
                setColor(7);
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}