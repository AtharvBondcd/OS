#include <stdio.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], pid[n], ft[n], tat[n], wt[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Burst time of P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    // sort by burst time
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++)
            if (bt[j] < bt[i]) {
                int t = bt[i]; bt[i] = bt[j]; bt[j] = t;
                t = pid[i]; pid[i] = pid[j]; pid[j] = t;
            }

    ft[0] = bt[0];
    for (int i = 1; i < n; i++)
        ft[i] = ft[i-1] + bt[i];

    for (int i = 0; i < n; i++) {
        tat[i] = ft[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\nPID\tBT\tFT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\n", pid[i], bt[i], ft[i], tat[i], wt[i]);

    return 0;
}
