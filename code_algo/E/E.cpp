#include <bits/stdc++.h>
using namespace std;

//
// Problem Solving
//

struct Expr {
    string text;
    string top_op;
};

vector<string> t;
int pos;
bool iR;
map<string, int> lvOp;
map<string, string> cvWord;

bool isOp(string s) {
    return lvOp.count(s);
}

bool isRevWord(string s) {
    return s == "reduce" || isOp(s);
}

Expr solve(int minLv) {
    Expr left;

    if (pos >= t.size()) { iR = true; return left; }

    if (t[pos] == "(") {
        pos++;
        left = solve(1);
        if (pos >= t.size() || t[pos] != ")") { iR = true; return left; }
        pos++;
    }
    else {
        string now = t[pos];
        pos++;
        if (pos < t.size() && t[pos] == "(") {
            if (isOp(now)) { iR = true; return left; }
            pos++;
            vector<Expr> a;

            if (pos < t.size() && t[pos] != ")") {
                a.push_back(solve(1));
                while (pos < t.size() && t[pos] == ",") {
                    pos++;
                    a.push_back(solve(1));
                }
            }

            if (pos >= t.size() || t[pos] != ")") { iR = true; return left; }
            pos++;

            if (now == "reduce") {
                if (a.size() != 3) { iR = true; return left; }
                left.text = "(reduce " + a[2].text + " from " + a[0].text + " by " + a[1].text + ")";
                left.top_op = "func";
            }
            else {
                if (a.size() != 2) { iR = true; return left; }
                left.text = "(" + now + " " + a[1].text + " with " + a[0].text + ")";
                left.top_op = "func";
            }
        }
        else {
            if (isRevWord(now)) { iR = true; return left; }
            left.text = now;
            left.top_op = "var";
        }
    }

    while (pos < t.size()) {
        string op = t[pos];
        if (!isOp(op)) break;
        if (lvOp[op] < minLv) break;

        pos++;
        Expr right = solve(lvOp[op] + 1);
        
        if (op == "chop" || op == "slice") {
            if (left.top_op == "chop" || left.top_op == "slice" ||
                right.top_op == "chop" || right.top_op == "slice") {
                iR = true;
                return left;
            }
        }

        left.text = "(" + left.text + " " + cvWord[op] + " " + right.text + ")";
        left.top_op = op;
    }

    return left;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    string r;

    lvOp["stir"] = 1; lvOp["fold"] = 1;
    lvOp["chop"] = 2; lvOp["slice"] = 2;
    lvOp["mix"] = 3;  lvOp["pour"] = 3;
    lvOp["heat"] = 4; lvOp["cool"] = 4;

    cvWord["stir"] = "stirred-with"; cvWord["fold"] = "folded-into";
    cvWord["chop"] = "chopped-by";   cvWord["slice"] = "sliced-by";
    cvWord["mix"] = "mixed-with";    cvWord["pour"] = "poured-into";
    cvWord["heat"] = "heated-by";    cvWord["cool"] = "cooled-by";

    while (getline(cin, r)) {
        t.clear();
        string curr = "";

        for (char c : r) {
            if (isalnum((unsigned char) c)) { curr += c; }
            else {
                if (curr != "") {
                    t.push_back(curr);
                    curr = "";
                }
                if (c == '(' || c == ')' || c == ',') {
                    string tt = "";
                    tt += c;
                    t.push_back(tt);
                }
            }
        }
        if (curr != "") t.push_back(curr);

        if (t.empty()) {
            cout << "INVALID RECIPE\n";
            continue;
        }

        pos = 0;
        iR = false;

        Expr ans = solve(1);

        if (iR || pos != t.size()) cout << "INVALID RECIPE\n";
        else cout << ans.text << "\n";
    }
    
    return 0;
}
