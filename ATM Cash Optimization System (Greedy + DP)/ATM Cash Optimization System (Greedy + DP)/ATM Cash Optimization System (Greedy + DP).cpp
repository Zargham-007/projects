#include <iostream>
#include <vector>
#include <climits>
using namespace std;

/*
-------------------------------------------------
Function: greedyWithdraw
Purpose : Withdraw cash using Greedy Algorithm
Logic   : Always pick the largest denomination first
-------------------------------------------------
*/
void greedyWithdraw(int amount, vector<int>& denominations)
{
    cout << "\n--- Greedy Approach ---\n";

    for (int i = 0; i < denominations.size(); i++)
    {
        int note = denominations[i];

        // Count how many notes of this denomination can be used
        int count = amount / note;

        if (count > 0)
        {
            cout << "Rs. " << note << " x " << count << endl;
            amount -= note * count;
        }
    }

    // If amount is not zero, greedy failed
    if (amount != 0)
    {
        cout << "Greedy approach failed to give exact solution.\n";
    }
}

/*
-------------------------------------------------
Function: dpWithdraw
Purpose : Withdraw cash using Dynamic Programming
Logic   : Finds minimum number of notes for exact amount
-------------------------------------------------
*/
void dpWithdraw(int amount, vector<int>& denominations)
{
    cout << "\n--- Dynamic Programming Approach ---\n";

    // dp[i] will store minimum notes required for amount i
    vector<int> dp(amount + 1, INT_MAX);

    // To store last used denomination
    vector<int> used(amount + 1, -1);

    dp[0] = 0; // Base case

    // Build DP table
    for (int i = 1; i <= amount; i++)
    {
        for (int note : denominations)
        {
            if (i >= note && dp[i - note] != INT_MAX)
            {
                if (dp[i] > dp[i - note] + 1)
                {
                    dp[i] = dp[i - note] + 1;
                    used[i] = note;
                }
            }
        }
    }

    // If no solution
    if (dp[amount] == INT_MAX)
    {
        cout << "No possible way to withdraw this amount.\n";
        return;
    }

    // Count notes used
    vector<int> noteCount(denominations.size(), 0);

    int temp = amount;
    while (temp > 0)
    {
        int note = used[temp];
        for (int i = 0; i < denominations.size(); i++)
        {
            if (denominations[i] == note)
            {
                noteCount[i]++;
                break;
            }
        }
        temp -= note;
    }

    // Display result
    for (int i = 0; i < denominations.size(); i++)
    {
        if (noteCount[i] > 0)
        {
            cout << "Rs. " << denominations[i]
                << " x " << noteCount[i] << endl;
        }
    }

    cout << "Minimum notes used: " << dp[amount] << endl;
}

/*
-------------------------------------------------
Main Function
-------------------------------------------------
*/
int main()
{
    int amount;

    // ATM Denominations (can be modified)
    vector<int> denominations = { 5000, 1000, 500, 100, 50 };

    cout << "ATM Cash Optimization System\n";
    cout << "Enter withdraw amount: ";
    cin >> amount;

    // Greedy Method
    greedyWithdraw(amount, denominations);

    // Dynamic Programming Method
    dpWithdraw(amount, denominations);

    return 0;
}