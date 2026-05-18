#include "bits/stdc++.h"
using namespace std;

vector<int> power = {4, 1, 9, 10, 3};
int maxJump = 5;

struct Answer
{
     int size;
     string subsequence;
} answer;

Answer ListMaxJump()
{
     power.push_back(INT_MAX);

     vector<vector<int>> dp(power.size() + 1, vector<int>(power.size() + 1, 0));
     vector<vector<string>> reco(power.size() + 1, vector<string>(power.size() + 1, ""));

     for (int j = 0; j <= power.size(); j++)
     {
          dp[0][j] = 0;
          reco[0][j] = "";
     }

     for (int i = 1; i < power.size(); i++)
     {
          for (int j = i + 1; j <= power.size(); j++)
          {
               if (power[i - 1] > power[j - 1])
               {
                    dp[i][j] = dp[i - 1][j];
                    reco[i][j] = reco[i - 1][j];
               }
               else
               {
                    if (power[j - 1] == INT_MAX || power[j - 1] - power[i - 1] <= maxJump)
                    {
                         if (1 + dp[i - 1][i] > dp[i - 1][j])
                         {
                              dp[i][j] = 1 + dp[i - 1][i];
                              reco[i][j] = reco[i - 1][i] + " " + to_string(power[i - 1]);
                         }
                         else
                         {
                              dp[i][j] = dp[i - 1][j];
                              reco[i][j] = reco[i - 1][j];
                         }
                    }
                    else
                    {
                         dp[i][j] = dp[i - 1][j];
                         reco[i][j] = reco[i - 1][j];
                    }
               }
          }
     }

     answer.size = dp[power.size() - 1][power.size()];
     answer.subsequence = reco[power.size() - 1][power.size()];

     return answer;
}

int main()
{
     Answer ans = ListMaxJump();
     cout << "Max LIS length is: " << ans.size << endl;
     cout << "Subsequence of LIS is: " << ans.subsequence << endl;
}