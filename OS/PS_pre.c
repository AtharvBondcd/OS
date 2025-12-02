#include <stdio.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], pr[n], ft[n], tat[n], wt[n], rem[n];
    for (int i = 0; i < n; i++) {
        printf("Burst time of P%d: ", i+1);
        scanf("%d", &bt[i]);
        printf("Priority of P%d: ", i+1);
        scanf("%d", &pr[i]);
        rem[i] = bt[i];
    }

    int completed = 0, time = 0;
    while (completed != n) {
        int high = -1, idx = -1;

        for (int i = 0; i < n; i++)
            if (rem[i] > 0 && (idx == -1 || pr[i] < pr[idx])) {
                idx = i;
            }

        rem[idx]--;
        time++;

        if (rem[idx] == 0) {
            completed++;
            ft[idx] = time;
        }
    }

    for (int i = 0; i < n; i++) {
        tat[i] = ft[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\nPID\tPR\tBT\tFT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i+1, pr[i], bt[i], ft[i], tat[i], wt[i]);

    return 0;
}
