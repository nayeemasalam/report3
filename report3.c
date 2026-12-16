#include <stdio.h>
#include <string.h>

#define MAX_DIGITS 11
#define MAX_SUM 91

long long DigitDP(long long X, int S)
{
    if (X < 0)
        return 0;

    char num[MAX_DIGITS];
    sprintf(num, "%lld", X);

    int n = strlen(num);

    long long dp[MAX_DIGITS][MAX_SUM][2] = {0};


    dp[0][0][1] = 1;


    for (int pos = 0; pos < n; pos++)
    {
        for (int sum = 0; sum <= S; sum++)
        {
            for (int tight = 0; tight <= 1; tight++)
            {
                if (dp[pos][sum][tight] == 0)
                    continue;

                int limit;

                if (tight == 1)
                    limit = num[pos] - '0';
                else
                    limit = 9;


                for (int digit = 0; digit <= limit; digit++)
                {
                    int newSum = sum + digit;

                    if (newSum > S)
                        continue;

                    int newTight = tight &&
                                   (digit == limit);

                    dp[pos + 1][newSum][newTight] +=
                        dp[pos][sum][tight];
                }
            }
        }
    }


    return dp[n][S][0] + dp[n][S][1];
}

int main()
{
    FILE *fp = fopen("input.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening input file.\n");
        return 1;
    }

    long long L, R;
    int S;

    fscanf(fp, "%lld %lld %d", &L, &R, &S);

    fclose(fp);

    long long result = DigitDP(R, S) -
                       DigitDP(L - 1, S);

    printf("Count: %lld\n", result);

    return 0;
}
