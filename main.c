#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, x;
    if (scanf("%d %d", &n, &x) != 2) return 1;

    int *prices = (int *)malloc(n * sizeof(int));
    int *pages = (int *)malloc(n * sizeof(int));
    int *dp = (int *)calloc(x + 1, sizeof(int)); // calloc initializes all elements to 0

    if (!prices || !pages || !dp) {
        free(prices);
        free(pages);
        free(dp);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &prices[i]);
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    for (int i = 0; i < n; i++) {
        int price = prices[i];
        int pageCount = pages[i];

        // Iterate backwards to ensure each book is used at most once
        for (int j = x; j >= price; j--) {
            if (dp[j - price] + pageCount > dp[j]) {
                dp[j] = dp[j - price] + pageCount;
            }
        }
    }

    printf("%d\n", dp[x]);

    free(prices);
    free(pages);
    free(dp);

    return 0;
}