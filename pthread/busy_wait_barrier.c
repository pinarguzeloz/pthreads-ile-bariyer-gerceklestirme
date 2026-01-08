#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int A[ARRAY_SIZE];
long long global_sum = 0;

pthread_mutex_t sum_mutex = PTHREAD_MUTEX_INITIALIZER;

//busy wait barrier 
pthread_mutex_t barrier_mutex = PTHREAD_MUTEX_INITIALIZER;
int barrier_count = 0;

void barrier_busy_wait(int total_threads)
{
    pthread_mutex_lock(&barrier_mutex);
    barrier_count++;
    pthread_mutex_unlock(&barrier_mutex);

    // aktif bekleme
    while (barrier_count < total_threads)
        ;
}


void *worker(void *arg)
{
    long tid = (long)arg;

    int chunk = ARRAY_SIZE / NUM_THREADS;
    int start = tid * chunk;
    int end = (tid == NUM_THREADS - 1) ? ARRAY_SIZE : start + chunk;

    //faz1
    for (int i = start; i < end; i++)
        A[i] = A[i] * A[i];

    // barrier
    barrier_busy_wait(NUM_THREADS);

    // faz2
    long long local_sum = 0;
    for (int i = start; i < end; i++)
        local_sum += A[i];

    pthread_mutex_lock(&sum_mutex);
    global_sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];

    // diziyi doldur
    for (int i = 0; i < ARRAY_SIZE; i++)
        A[i] = 1 + (i % 10);

    // thread oluştur
    for (long i = 0; i < NUM_THREADS; i++)
        pthread_create(&threads[i], NULL, worker, (void *)i);

    // thread bekle
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("Toplam (busy-wait): %lld\n", global_sum);
    return 0;
}
