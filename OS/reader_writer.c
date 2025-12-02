#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int shared_data = 0;
pthread_rwlock_t rwlock;

void* reader(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_rwlock_rdlock(&rwlock);
        printf("Reader %d reads value = %d\n", id, shared_data);
        pthread_rwlock_unlock(&rwlock);
        sleep(1);
    }
}

void* writer(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_rwlock_wrlock(&rwlock);
        shared_data++;
        printf("Writer %d updates value to = %d\n", id, shared_data);
        pthread_rwlock_unlock(&rwlock);
        sleep(2);
    }
}

int main() {
    pthread_t r[3], w[2];
    int id_r[3] = {1,2,3};
    int id_w[2] = {1,2};

    pthread_rwlock_init(&rwlock, NULL);

    for (int i = 0; i < 3; i++)
        pthread_create(&r[i], NULL, reader, &id_r[i]);

    for (int i = 0; i < 2; i++)
        pthread_create(&w[i], NULL, writer, &id_w[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(r[i], NULL);

    for (int i = 0; i < 2; i++)
        pthread_join(w[i], NULL);

    pthread_rwlock_destroy(&rwlock);
    return 0;
}
