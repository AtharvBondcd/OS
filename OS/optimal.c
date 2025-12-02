#include <stdio.h>

int main() {
    int n, f;
    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];
    printf("Enter reference string: ");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    int frame[f], faults = 0;
    for (int i = 0; i < f; i++) frame[i] = -1;

    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i])
                hit = 1;

        if (!hit) {
            int idx = -1, farthest = -1;
            for (int j = 0; j < f; j++) {
                int k;
                for (k = i+1; k < n; k++)
                    if (frame[j] == pages[k])
                        break;

                if (k == n) { idx = j; break; }
                else if (k > farthest) { farthest = k; idx = j; }
            }

            frame[idx] = pages[i];
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);
    return 0;
}
