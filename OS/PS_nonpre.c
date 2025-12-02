#include <stdio.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], pr[n], pid[n], ft[n], tat[n], wt[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i+1;
        printf("Burst time of P%d: ", i+1);
        scanf("%d", &bt[i]);
        printf("Priority of P%d: ", i+1);
        scanf("%d", &pr[i]);
    }

    // sort by priority
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++)
            if (pr[j] < pr[i]) {
                int t=pr[i]; pr[i]=pr[j]; pr[j]=t;
                t=bt[i]; bt[i]=bt[j]; bt[j]=t;
                t=pid[i]; pid[i]=pid[j]; pid[j]=t;
            }

    ft[0] = bt[0];
    for (int i = 1; i < n; i++)
        ft[i] = ft[i-1] + bt[i];

    for (int i = 0; i < n; i++) {
        tat[i] = ft[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\nPID\tPR\tBT\tFT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", pid[i], pr[i], bt[i], ft[i], tat[i], wt[i]);

    return 0;
}
