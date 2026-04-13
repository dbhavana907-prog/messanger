#include "SearchEngine.h"
#include <algorithm>

int SearchEngine::editDistance(string a, string b) {

    int m = a.size(), n = b.size();

    vector<vector<int>> dp(m+1, vector<int>(n+1));

    for(int i=0;i<=m;i++) dp[i][0]=i;
    for(int j=0;j<=n;j++) dp[0][j]=j;

    for(int i=1;i<=m;i++) {
        for(int j=1;j<=n;j++) {

            if(a[i-1]==b[j-1])
                dp[i][j]=dp[i-1][j-1];
            else
                dp[i][j]=1+min({dp[i-1][j],
                                dp[i][j-1],
                                dp[i-1][j-1]});
        }
    }

    return dp[m][n];
}

string SearchEngine::suggest(string input, vector<string> words) {

    int bestDist = 1e9;
    string bestWord = "";

    for(string w : words) {

        int d = editDistance(input, w);

        if(d < bestDist) {
            bestDist = d;
            bestWord = w;
        }
    }

    if(bestDist <= 2)
        return bestWord;

    return "";
}