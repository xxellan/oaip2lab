#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

void longestCommonSubstring(char a[], char b[], char result[]) {
    int n = strlen(a);
    int m = strlen(b);
    int maxLen = 0;
    int endPos = 0;
    int dp[100][100] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                if (dp[i][j] > maxLen) {
                    maxLen = dp[i][j];
                    endPos = i;
                }
            }
        }
    }

    if (maxLen > 0) {
        strncpy(result, a + endPos - maxLen, maxLen);
        result[maxLen] = '\0';
    } else {
        result[0] = '\0';
    }
}

int main() {
    const int N = 10;
    const int L = 100;
    char words[N][L];

    cout << "Enter 10 words (Latin letters only):\n";
    for (int i = 0; i < N; i++) {
        cin >> words[i];
    }

    int countB = 0;
    for (int i = 0; i < N; i++) {
        if (tolower(words[i][0]) == 'b') countB++;
    }

    int maxLen = 0;
    for (int i = 0; i < N; i++) {
        int len = strlen(words[i]);
        if (len > maxLen) maxLen = len;
    }

    int countC = 0;
    for (int i = 0; words[2][i] != '\0'; i++) {
        if (tolower(words[2][i]) == 'c') countC++;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; words[i][j] != '\0'; j++) {
            words[i][j] = toupper(words[i][j]);
        }
    }

    int countMatch = 0;
    for (int i = 0; i < N; i++) {
        int len = strlen(words[i]);
        if (len >= 2 && words[i][1] == words[i][len - 2]) countMatch++;
    }

    char longest[L] = "";
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            char temp[L];
            longestCommonSubstring(words[i], words[j], temp);
            if (strlen(temp) > strlen(longest)) {
                strcpy(longest, temp);
            }
        }
    }

    cout << "\nNumber of words starting with 'b': " << countB;
    cout << "\nLength of the longest word: " << maxLen;
    cout << "\nNumber of 'c' letters in the third word: " << countC;
    cout << "\nAll words in uppercase:\n";
    for (int i = 0; i < N; i++) cout << words[i] << " ";
    cout << "\nNumber of words with matching 2nd and 2nd-to-last letters: " << countMatch;
    cout << "\nLongest common substring between any two words: "
         << (strlen(longest) ? longest : (char*)"none");
    cout << endl;

    return 0;
}