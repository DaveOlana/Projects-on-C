#include <stdio.h>
#include <stdlib.h>

#define MAX_PEOPLE 10
#define MAX_COINS 20

int n, m;
char names[MAX_PEOPLE][50];
int coins[MAX_COINS];
int coinsPerPerson, weightPerPerson;
int assigned[MAX_PEOPLE][MAX_COINS];
int coinCount[MAX_PEOPLE];
int weightSum[MAX_PEOPLE];
int solutionFound = 0;

void backtrack(int coinIndex) {

    // 🔵 NEW: If a solution is already found, stop EVERYTHING
    if (solutionFound) return;

    if (coinIndex == m) {
        for (int i = 0; i < n; i++) {
            if (coinCount[i] != coinsPerPerson || weightSum[i] != weightPerPerson)
                return;
        }

        solutionFound = 1;

        printf("\n--- Equal Distribution Found ---\n");
        for (int i = 0; i < n; i++) {
            printf("%s gets: ", names[i]);
            for (int j = 0; j < coinCount[i]; j++) {
                printf("%dg ", assigned[i][j]);
            }
            printf("(Total weight: %d)\n", weightSum[i]);
        }
        return;
    }

    for (int i = 0; i < n; i++) {

        if (solutionFound) return;

        if (coinCount[i] < coinsPerPerson &&
            weightSum[i] + coins[coinIndex] <= weightPerPerson)
        {
            assigned[i][coinCount[i]] = coins[coinIndex];
            coinCount[i]++;
            weightSum[i] += coins[coinIndex];

            backtrack(coinIndex + 1);

            if (solutionFound) return;

            coinCount[i]--;
            weightSum[i] -= coins[coinIndex];
        }
    }
}

int main() {
    printf("How many people? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter name of person %d: ", i+1);
        scanf("%s", names[i]);
    }

    printf("How many coins? ");
    scanf("%d", &m);

    int totalWeight = 0;
    printf("Enter weights of coins:\n");
    for (int i = 0; i < m; i++) {
        scanf("%d", &coins[i]);
        totalWeight += coins[i];
    }

    if (m % n != 0 || totalWeight % n != 0) {
        printf("It can't be shared equally.\n");
        return 0;
    }

    coinsPerPerson = m / n;
    weightPerPerson = totalWeight / n;

    backtrack(0);

    if (!solutionFound) {
        printf("It can't be shared equally.\n");
    }

    return 0;
}
