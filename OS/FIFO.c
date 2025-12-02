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

    int frame[f], index = 0, faults = 0;
    for (int i = 0; i < f; i++) frame[i] = -1;

    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i])
                hit = 1;

        if (!hit) {
            frame[index] = pages[i];
            index = (index + 1) % f;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);
    return 0;
}
